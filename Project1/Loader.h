#pragma once

#include "RawModel.h"
#include "Mesh.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <assimp/scene.h>

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "ModelTexture.h"




class Mesh;

class Loader
{
public:
	static const aiScene* LoadScene(std::string filename, unsigned int flags);
	static Mesh* LoadModel(std::string filename);
	static void UpdateVBO(int vbo, std::vector<float> data);
	static int CreateEmptyVBO(int floatCount);
	static void addInstancedAttribute(int vao, int vbo, int attribute, int dataSize, int instancedDataLength, int offset);
	static void Clear();
	static GLuint LoadTexture(std::string file);
	// Decodes the textures in parallel and uploads them, so that the
	// LoadTexture calls that follow find them in the cache
	static void PreloadTextures(const std::vector<std::string>& files);
	static GLuint LoadCubeMap(std::vector<std::string> filename);

	static RawModel loadToVAO(std::vector<glm::vec2> positions);
	static RawModel loadToVAO(std::vector<glm::vec3> positions);
private:
	static std::vector<GLuint> vaos;
	static std::vector<GLuint> vbos;
	static std::vector<GLuint> textureList;
	//unordered_map<string, ModelTexture*> textureMap;
	static std::unordered_map<std::string, unsigned int> textureMap;
	static std::unordered_map<std::string, const aiScene *> scenesMap;
	static std::unordered_map<std::string, Mesh*> modelsMap;

	/*RawModel loadToVAO(vector<vec3> positions, vector<vec2> textureCoord, vector<vec3> normals, vector<int> indices);
	*/ // GUI
	static GLuint createVAO();

	template <typename T>
	static void storeDataInAttributeList(int attributeNumber, std::vector<T> data);
	static void unbindVAO();
	//void bindIndicesBuffer(vector<int> indices);
};

