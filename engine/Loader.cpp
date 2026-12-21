/*
 * Loader.cpp
 */

#include "Loader.h"

#include <algorithm>
#include <atomic>
#include <iostream>
#include <thread>

#include <stb_image.h>

#include "Game.h"
#include "Resources.h"

std::vector<GLuint> Loader::vaos;
std::vector<GLuint> Loader::vbos;
std::vector<GLuint> Loader::textureList;
std::unordered_map<std::string, unsigned int> Loader::textureMap;
std::unordered_map<std::string, const aiScene*> Loader::scenesMap;
std::unordered_map<std::string, Mesh*> Loader::modelsMap;

// The game treats animation times as seconds (1 tick = 1 s), which is what older
// assimp gave for Collada. Current assimp gives milliseconds (1000 ticks/s), which
// made durations 1000x too long (and the precomputed frames 1000x too many).
// Convert every animation to seconds.
// (Some clips, e.g. hans.dae's Run and Sprint, also have keys at negative times: that part
// is a held pose before the cycle, and the game plays [0, duration], which is the cycle.)
static void AnimationsToSeconds(const aiScene* scene) {
	for (unsigned int a = 0; a < scene->mNumAnimations; a++) {
		aiAnimation* anim = scene->mAnimations[a];
		const double ticksPerSecond = anim->mTicksPerSecond;
		if (ticksPerSecond == 0.0 || ticksPerSecond == 1.0) {
			continue;
		}
		for (unsigned int c = 0; c < anim->mNumChannels; c++) {
			aiNodeAnim* channel = anim->mChannels[c];
			for (unsigned int k = 0; k < channel->mNumPositionKeys; k++) {
				channel->mPositionKeys[k].mTime /= ticksPerSecond;
			}
			for (unsigned int k = 0; k < channel->mNumRotationKeys; k++) {
				channel->mRotationKeys[k].mTime /= ticksPerSecond;
			}
			for (unsigned int k = 0; k < channel->mNumScalingKeys; k++) {
				channel->mScalingKeys[k].mTime /= ticksPerSecond;
			}
		}
		anim->mDuration /= ticksPerSecond;
		anim->mTicksPerSecond = 1.0;
	}
}

const aiScene* Loader::LoadScene(std::string filename, unsigned int flags) {
	const aiScene* aux;
	if (scenesMap.find(filename) == scenesMap.end()) {
		aux = aiImportFile(Resources::Path(filename).c_str(), flags);
		if (aux) {
			AnimationsToSeconds(aux);
		}

		scenesMap[filename] = aux;
	} else {
		aux = scenesMap[filename];
	}

	return aux;
}

Mesh* Loader::LoadModel(std::string filename) {
	if (modelsMap.find(filename) == modelsMap.end()) {
		Game::GetInstance()->LoadingProgress();
		Mesh* mesh = new Mesh(filename);
		modelsMap[filename] = mesh;
	}

	return modelsMap[filename];
}

void Loader::UpdateVBO(int vbo, std::vector<float> data) {
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * data.size(), data.data(), GL_STREAM_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * data.size(), data.data());
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

int Loader::CreateEmptyVBO(int floatCount) {
	GLuint vbo;
	glGenBuffers(1, &vbo);
	vbos.emplace_back(vbo);

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, floatCount * 4, nullptr, GL_STREAM_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	return vbo;
}

void Loader::AddInstancedAttribute(int vao, int vbo, int attribute, int dataSize, int instancedDataLength, int offset) {
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBindVertexArray(vao);
	glVertexAttribPointer(attribute, dataSize, GL_FLOAT, false, instancedDataLength * 4, (void*)(offset * 4));
	glVertexAttribDivisor(attribute, 1);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

//
//

RawModel Loader::LoadToVao(std::vector<glm::vec2> positions) {
	GLuint vaoID = CreateVao();
	StoreDataInAttributeList(0, positions);
	UnbindVao();
	return RawModel(vaoID, positions.size());
}

RawModel Loader::LoadToVao(std::vector<glm::vec3> positions) {
	GLuint vaoID = CreateVao();
	StoreDataInAttributeList(0, positions);
	UnbindVao();
	return RawModel(vaoID, positions.size());
}

void Loader::Clear() {
	while (!vbos.empty()) {
		glDeleteBuffers(1, &vbos.back());
		vbos.pop_back();
	}

	while (!vaos.empty()) {
		glDeleteVertexArrays(1, &vaos.back());
		vaos.pop_back();
	}

	for (auto i = modelsMap.begin(); i != modelsMap.end(); i++) {
		delete i->second;
	}

	modelsMap.clear();

	for (auto i = scenesMap.begin(); i != scenesMap.end(); i++) {
		aiReleaseImport(i->second);
	}

	scenesMap.clear();

	while (!textureList.empty()) {
		glDeleteTextures(1, &textureList.back());
		textureList.pop_back();
	}
}

// Always RGBA, like DevIL did: RGB gets alpha 1, grayscale fills R, G and B.
// stb_image's first row is the top of the image (DevIL's IL_ORIGIN_UPPER_LEFT).
// Thread-safe: only decodes, no OpenGL calls.
static unsigned char* DecodeImage(const std::string& file, int& width, int& height) {
	int channels = 0;
	return stbi_load(Resources::Path(file).c_str(), &width, &height, &channels, 4);
}

// Uploads decoded RGBA pixels as a mipmapped texture (OpenGL thread only)
static GLuint CreateTexture(int width, int height, const unsigned char* data) {
	GLuint textureID = 0;
	glGenTextures(1, &textureID);

	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, -0.4F);
	return textureID;
}

void Loader::PreloadTextures(const std::vector<std::string>& files) {
	std::vector<std::string> todo;
	for (const std::string& file : files) {
		if (!textureMap.contains(file) && std::find(todo.begin(), todo.end(), file) == todo.end()) {
			todo.push_back(file);
		}
	}
	if (todo.empty()) {
		return;
	}

	struct Decoded {
		int width = 0, height = 0;
		unsigned char* data = nullptr;
	};
	std::vector<Decoded> decoded(todo.size());

	// PNG decoding is the slow part: run it on all cores
	std::vector<std::thread> workers;
	std::atomic<size_t> next{0};
	const unsigned int threadCount = std::max(1u, std::min<unsigned int>(std::thread::hardware_concurrency(), (unsigned int)todo.size()));
	for (unsigned int t = 0; t < threadCount; t++) {
		workers.emplace_back([&] {
			for (size_t i = next++; i < todo.size(); i = next++) {
				decoded[i].data = DecodeImage(todo[i], decoded[i].width, decoded[i].height);
			}
		});
	}
	for (std::thread& worker : workers) {
		worker.join();
	}

	for (size_t i = 0; i < todo.size(); i++) {
		if (!decoded[i].data) {
			continue; // LoadTexture will report it as 0, as before
		}
		textureMap[todo[i]] = CreateTexture(decoded[i].width, decoded[i].height, decoded[i].data);
		Game::GetInstance()->LoadingProgress();
		stbi_image_free(decoded[i].data);
	}
}

GLuint Loader::LoadTexture(std::string file) {
	if (textureMap.find(file) != textureMap.end()) {
		return textureMap[file];
	}

	int width = 0, height = 0;
	unsigned char* data = DecodeImage(file, width, height);
	if (!data) {
		return 0;
	}

	GLuint textureID = CreateTexture(width, height, data);
	stbi_image_free(data);
	Game::GetInstance()->LoadingProgress();

	textureMap[file] = textureID;

	return textureID;
}

GLuint Loader::LoadCubeMap(std::vector<std::string> filename) {
	if (textureMap.find(filename[0]) != textureMap.end()) {
		return textureMap[filename[0]];
	}

	GLuint textureID = NULL;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

	int width, height, nrChannels;
	unsigned char* data;

	for (int i = 0; i < 6; i++) {
		data = stbi_load(Resources::Path(filename[i]).c_str(), &width, &height, &nrChannels, 3);
		if (data == nullptr) {
			std::cerr << "Could not load sky face " << filename[i] << std::endl;
			continue;
		}
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
		stbi_image_free(data);
	}
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	textureMap[filename[0]] = textureID;
	return textureID;
}
//
GLuint Loader::CreateVao() {
	GLuint vao;
	glGenVertexArrays(1, &vao);
	vaos.emplace_back(vao);
	glBindVertexArray(vao);
	return vao;
}
//
template <typename T>
void Loader::StoreDataInAttributeList(int attributeNumber, std::vector<T> data) {
	GLuint vbo;
	vbos.emplace_back(vbo);

	int coordinateSize = 3;

	if (std::is_same<T, glm::vec4>::value) {
		coordinateSize = 4;
	} else if (std::is_same<T, glm::vec2>::value) {
		coordinateSize = 2;
	}

	// Gera o Vertex Buffer Object
	glGenBuffers(1, &vbo);
	// Bind our first VBO as being the active buffer and storing vertex attributes (coordinates)
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	// Copy the vertex data from vertices to our buffer
	glBufferData(GL_ARRAY_BUFFER, sizeof(T) * data.size(), data.data(), GL_STATIC_DRAW);
	glVertexAttribPointer(attributeNumber, coordinateSize, GL_FLOAT, GL_FALSE, 0, (void*)nullptr);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Loader::UnbindVao() {
	glBindVertexArray(0);
}
