/*
 * Loader.h
 *
 * Loads models (assimp), textures and cube maps, and keeps them cached.
 */

#ifndef LOADER_H_
#define LOADER_H_

#include <string>
#include <unordered_map>
#include <vector>

#include <assimp/scene.h>
#include <GL/glew.h>
#include <glm/glm.hpp>

#include "Mesh.h"
#include "ModelTexture.h"
#include "RawModel.h"

class Mesh;

class Loader {
public:
	static const aiScene* LoadScene(std::string filename, unsigned int flags);
	static Mesh* LoadModel(std::string filename);
	static void UpdateVBO(int vbo, std::vector<float> data);
	static int CreateEmptyVBO(int floatCount);
	static void AddInstancedAttribute(int vao, int vbo, int attribute, int dataSize, int instancedDataLength, int offset);
	static void Clear();
	static GLuint LoadTexture(std::string file);
	// Decodes the textures in parallel and uploads them, so that the
	// LoadTexture calls that follow find them in the cache
	static void PreloadTextures(const std::vector<std::string>& files);
	static GLuint LoadCubeMap(std::vector<std::string> filename);

	static RawModel LoadToVao(std::vector<glm::vec2> positions);
	static RawModel LoadToVao(std::vector<glm::vec3> positions);

private:
	static std::vector<GLuint> vaos;
	static std::vector<GLuint> vbos;
	static std::vector<GLuint> textureList;
	static std::unordered_map<std::string, unsigned int> textureMap;
	static std::unordered_map<std::string, const aiScene*> scenesMap;
	static std::unordered_map<std::string, Mesh*> modelsMap;

	// GUI
	static GLuint CreateVao();

	template <typename T>
	static void StoreDataInAttributeList(int attributeNumber, std::vector<T> data);
	static void UnbindVao();
};

#endif /* LOADER_H_ */
