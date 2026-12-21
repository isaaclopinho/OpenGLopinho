#include "Mesh.h"
#include <algorithm>

#ifdef __APPLE__
#define memcpy_s(a,b,c,d) memcpy(a,c,d);
#endif
#define POSITION_LOCATION    0
#define TEX_COORD_LOCATION   1
#define NORMAL_LOCATION      2
#define BONE_ID_LOCATION     3
#define BONE_WEIGHT_LOCATION 4

#define FPS 60

Mesh::MeshEntry::MeshEntry() {
	baseVertex = 0;
	baseIndex = 0;
	numIndices = 0;
	materialIndex = INVALID_MATERIAL;
};

void Mesh::VertexBoneData::AddBoneData(unsigned int boneID, float weight) {
	for (unsigned int i = 0; i < NUM_BONES_PER_INDEX; i++) {
		if (weights[i] == 0) {
			IDs[i] = boneID;
			weights[i] = weight;
			return;
		}
	}
}

Mesh::Mesh(std::string filename)
{
	
	diffuseDefault = new ModelTexture(Loader::LoadTexture("res/textureDefault/diffuse.png"));
	normalDefault = new ModelTexture(Loader::LoadTexture("res/textureDefault/normal.png"));
	emissiveDefault = new ModelTexture(Loader::LoadTexture("res/textureDefault/emissive.png"));
	specularDefault = new ModelTexture(Loader::LoadTexture("res/textureDefault/specular.png"));

	VAO = 0;
	memset(&mBuffers, 0, sizeof(unsigned int)*NUMOFVBS);
	mNumofBones = 0;
	mpScene = nullptr;
	animated = 0;
	LoadMesh(filename);
}

Mesh::~Mesh()
{
	Clear();
}

bool Mesh::LoadMesh(const std::string filename)
{

	Clear();

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(NUMOFVBS, mBuffers);

	bool ret = false;
	// LimitBoneWeights: the shaders take 4 bones per vertex; the code used to drop the
	// extra weights in file order instead of keeping the strongest ones
	mpScene = Loader::LoadScene(filename, aiProcess_Triangulate 
		| aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices | aiProcess_FlipUVs | aiProcess_LimitBoneWeights);
	/*aiImportFile(filename.c_str(), aiProcess_Triangulate
	| aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices);*/

	if (mpScene != nullptr) {
		aiMatrix4x4 global = mpScene->mRootNode->mTransformation;
		mGlobalInverseTransform = glm::transpose(Maths::Mat4FromAiMat4(global.Inverse())); // see BuildSkeleton

		ret = InitFromScene(mpScene, filename);
	}
	else {
		std::cout << "Error parsing " << filename << " " << aiGetErrorString() << std::endl;
	}

	glBindVertexArray(0);
	return ret;
}

void Mesh::Render()
{
	glBindVertexArray(VAO);

	for (auto & mEntrie : mEntries) {

		const unsigned int materialIndex = mEntrie.materialIndex;

		if (materialIndex < mTextures.size()) {
			
			////mTextures[materialIndex]->textureID, mSpecularMaps[materialIndex]->textureID,mEmissiveMaps[materialIndex]->textureID, mNormalMaps[materialIndex]->textureID);
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, mTextures[materialIndex]->textureID);
			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_2D, mSpecularMaps[materialIndex]->textureID);
			glActiveTexture(GL_TEXTURE2);
			glBindTexture(GL_TEXTURE_2D, mEmissiveMaps[materialIndex]->textureID);
			glActiveTexture(GL_TEXTURE3);
			glBindTexture(GL_TEXTURE_2D, mNormalMaps[materialIndex]->textureID);
			
		}

		glDrawElementsBaseVertex(GL_TRIANGLES, mEntrie.numIndices, GL_UNSIGNED_INT, (void*)(sizeof(unsigned int)*mEntrie.baseIndex), mEntrie.baseVertex);
	}
	
	glBindVertexArray(0);
}

void Mesh::LoadAnimations()
{
	for (unsigned int i = 0; i < mpScene->mNumAnimations; i++) {
		aiAnimation* aux = mpScene->mAnimations[i];

		std::cout << aux->mName.C_Str() << std::endl;

		animationMap[aux->mName.C_Str()] = aux;

		if (skeleton.empty())
			BuildSkeleton();
		const std::vector<const aiNodeAnim*> channels = ChannelsPerNode(aux);
		std::vector<glm::mat4> globals;

		float ticksPerSec = FPS;//aux->mTicksPerSecond;
		int nofFrames = aux->mDuration/(1./ticksPerSec);
		float timePerFrame = aux->mDuration / nofFrames;
		float cumulativeTime = 0;

		std::vector<std::vector<glm::mat4>>& matrices = cachedTransformations[aux->mName.C_Str()];
		matrices.clear();
		matrices.reserve(nofFrames);
		for (int j = 0; j < nofFrames; j++, cumulativeTime += timePerFrame) {
			std::vector<glm::mat4> transforms;
			ComputeBoneTransforms(aux, channels, cumulativeTime, transforms, globals);
			matrices.emplace_back(std::move(transforms));
		}
	}

	int i = 1;
	return;
}



bool Mesh::InitFromScene(const aiScene * pScene, const std::string filename)
{
	mEntries.resize(pScene->mNumMeshes);
	mTextures.resize(pScene->mNumMaterials);
	mNormalMaps.resize(pScene->mNumMaterials);
	mSpecularMaps.resize(pScene->mNumMaterials);
	mEmissiveMaps.resize(pScene->mNumMaterials);

	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec2> texCoords;
	std::vector<VertexBoneData> bones;
	std::vector<unsigned int> indices;

	unsigned int numVertices = 0;
	unsigned int numIndices = 0;

	//ADJENCY SHIET GOES HERE SEE TUTORIAL 39 folder

	for (unsigned int i = 0; i < mEntries.size(); i++) {
		mEntries[i].materialIndex = mpScene->mMeshes[i]->mMaterialIndex;
		mEntries[i].numIndices = mpScene->mMeshes[i]->mNumFaces * 3;
		mEntries[i].baseVertex = numVertices;
		mEntries[i].baseIndex = numIndices;

		numVertices += mpScene->mMeshes[i]->mNumVertices;
		numIndices += mEntries[i].numIndices;
	}

	positions.reserve(numVertices);
	normals.reserve(numVertices);
	texCoords.reserve(numVertices);
	bones.resize(numVertices);
	indices.reserve(numIndices);

	if (mpScene->mNumAnimations > 0) {
		animated = 1;
	}

	for (unsigned int i = 0; i < mEntries.size(); i++) {
		const aiMesh* paiMesh = pScene->mMeshes[i];
		InitMesh(i, paiMesh, positions, normals, texCoords, bones, indices);
	}

	if (!InitMaterials(pScene, filename)) {
		return false;
	}

	for (const glm::vec3& p : positions)
		boundingRadius = std::max(boundingRadius, glm::length(p));
	if (animated)
		boundingRadius *= 1.5f; // animation can move parts past the bind pose

	LoadAnimations();

	glBindBuffer(GL_ARRAY_BUFFER, mBuffers[POSVB]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(positions[0]) * positions.size(), &positions[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(POSITION_LOCATION);
	glVertexAttribPointer(POSITION_LOCATION, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

	glBindBuffer(GL_ARRAY_BUFFER, mBuffers[TEXCVB]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(texCoords[0]) * texCoords.size(), &texCoords[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(TEX_COORD_LOCATION);
	glVertexAttribPointer(TEX_COORD_LOCATION, 2, GL_FLOAT, GL_FALSE, 0, nullptr);

	glBindBuffer(GL_ARRAY_BUFFER, mBuffers[NORMVB]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(normals[0]) * normals.size(), &normals[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(NORMAL_LOCATION);
	glVertexAttribPointer(NORMAL_LOCATION, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

	//if (bones.size() > 0) {

	std::vector<unsigned int> auxIDs;
	std::vector<float> auxWeights;

	for (auto & bone : bones) {
		auxIDs.emplace_back(bone.IDs[0]);
		auxIDs.emplace_back(bone.IDs[1]);
		auxIDs.emplace_back(bone.IDs[2]);
		auxIDs.emplace_back(bone.IDs[3]);

		float normalize = bone.weights[0] + bone.weights[1] + bone.weights[2] + bone.weights[3];
		if (normalize == 0)
			normalize = 1; // no bones: keep the weights at 0 (not NaN); the shaders leave it unskinned

		auxWeights.emplace_back(bone.weights[0] / normalize);
		auxWeights.emplace_back(bone.weights[1] / normalize);
		auxWeights.emplace_back(bone.weights[2] / normalize);
		auxWeights.emplace_back(bone.weights[3] / normalize);
	}
	/*
	glBindBuffer(GL_ARRAY_BUFFER, mBuffers[BONEVB]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(bones[0]) * bones.size(), &bones[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(BONE_ID_LOCATION);
	glVertexAttribIPointer(BONE_ID_LOCATION, 4, GL_INT, sizeof(VertexBoneData), (const GLvoid*)0);
	glEnableVertexAttribArray(BONE_WEIGHT_LOCATION);
	glVertexAttribPointer(BONE_WEIGHT_LOCATION, 4, GL_FLOAT, GL_FALSE, sizeof(VertexBoneData), (const GLvoid*)16);*/

	glBindBuffer(GL_ARRAY_BUFFER, mBuffers[BONEVB]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(auxIDs[0]) * auxIDs.size(), &auxIDs[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(BONE_ID_LOCATION);
	glVertexAttribIPointer(BONE_ID_LOCATION, 4, GL_INT, 0, nullptr);

	glBindBuffer(GL_ARRAY_BUFFER, mBuffers[BONEWEIGHT]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(auxWeights[0]) * auxWeights.size(), &auxWeights[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(BONE_WEIGHT_LOCATION);
	glVertexAttribPointer(BONE_WEIGHT_LOCATION, 4, GL_FLOAT, GL_FALSE, 0, nullptr);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mBuffers[INDEXBUFFER]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * indices.size(), &indices[0], GL_STATIC_DRAW);

	return glGetError() == GL_NO_ERROR;
}

void Mesh::InitMesh(unsigned int index, const aiMesh * paiMesh, std::vector<glm::vec3>& positions, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoords, std::vector<VertexBoneData>& bones, std::vector<unsigned int>& indices)
{
	mEntries[index].materialIndex = paiMesh->mMaterialIndex;

	const aiVector3D zero3D(0.f, 0.f, 0.f);

	for (unsigned int i = 0; i < paiMesh->mNumVertices; i++) {
		const aiVector3D* pPos = &(paiMesh->mVertices[i]);
		const aiVector3D* pNormal = &(paiMesh->mNormals[i]);
		const aiVector3D* pTexCoord = paiMesh->HasTextureCoords(0) ? &(paiMesh->mTextureCoords[0][i]) : &zero3D;

		positions.emplace_back(glm::vec3(pPos->x, pPos->y, pPos->z));
		normals.emplace_back(glm::vec3(pNormal->x, pNormal->y, pNormal->z));
		texCoords.emplace_back(glm::vec2(pTexCoord->x, pTexCoord->y));
	}

	LoadBones(index, paiMesh, bones);

	for (unsigned int i = 0; i < paiMesh->mNumFaces; i++) {
		aiFace& face = paiMesh->mFaces[i];

		indices.emplace_back(face.mIndices[0]);
		indices.emplace_back(face.mIndices[1]);
		indices.emplace_back(face.mIndices[2]);
	}
}

bool Mesh::InitMaterials(const aiScene * pScene, const std::string filename)
{
	std::string::size_type SlashIndex = filename.find_last_of("/");
	std::string Dir;

	if (SlashIndex == std::string::npos) {
		Dir = ".";
	}
	else if (SlashIndex == 0) {
		Dir = "/";
	}
	else {
		Dir = filename.substr(0, SlashIndex);
	}

	bool ret = true;

	// Decode every texture of the model at once (in parallel); the loop below
	// then gets them from the loader's cache
	std::vector<std::string> texturePaths;
	for (unsigned int i = 0; i < pScene->mNumMaterials; i++) {
		for (aiTextureType type : { aiTextureType_DIFFUSE, aiTextureType_NORMALS, aiTextureType_EMISSIVE, aiTextureType_SPECULAR }) {
			aiString path;
			if (pScene->mMaterials[i]->GetTextureCount(type) > 0
				&& pScene->mMaterials[i]->GetTexture(type, 0, &path, nullptr, nullptr, nullptr, nullptr, nullptr) == AI_SUCCESS)
				texturePaths.push_back(Dir + "/" + path.data);
		}
	}
	Loader::PreloadTextures(texturePaths);

	for (unsigned int i = 0; i < pScene->mNumMaterials; i++) {
		const aiMaterial* pMaterial = pScene->mMaterials[i];

		mTextures[i] = NULL;
		mNormalMaps[i] = NULL;
		mEmissiveMaps[i] = NULL;
		mSpecularMaps[i] = NULL;

		if (pMaterial->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
			aiString path;

			//std::cout << "diffuse " << i << std::endl;
			if (pMaterial->GetTexture(aiTextureType_DIFFUSE, 0, &path, nullptr, nullptr, nullptr, nullptr, nullptr) == AI_SUCCESS) {
				std::string fullpath = Dir + "/" + path.data;

				mTextures[i] = new ModelTexture(Loader::LoadTexture(fullpath));

				if (mTextures[i] != NULL) {
					//pMaterial->mProperties[k] pontos interessantes k = 9 shininess , 10 reflectivity, 11 refraction, 12 opacity 
					for (int k = 0; k < pMaterial->mNumProperties; k++) {
						if (pMaterial->mProperties[k]->mKey.data == "$mat.shininess") {
							std::vector<char> data(pMaterial->mProperties[k]->mDataLength);
							memcpy_s(data.data(), pMaterial->mProperties[k]->mDataLength, pMaterial->mProperties[k]->mData, pMaterial->mProperties[k]->mDataLength);
							float toFloat;
							memcpy_s(&toFloat, sizeof(float), data.data(), data.size() * sizeof(char));
							mTextures[i]->shineDamper = toFloat;
						}

						if (pMaterial->mProperties[k]->mKey.data == "$mat.reflectivity") {
							std::vector<char> data(pMaterial->mProperties[k]->mDataLength);
							memcpy_s(data.data(), pMaterial->mProperties[k]->mDataLength, pMaterial->mProperties[k]->mData, pMaterial->mProperties[k]->mDataLength);
							float toFloat;
							memcpy_s(&toFloat, sizeof(float), data.data(), data.size() * sizeof(char));
							mTextures[i]->reflectivity = toFloat;
						}
					}
				}

			}

		}
		if (pMaterial->GetTextureCount(aiTextureType_SHININESS) > 0) {
			//std::cout << "Here!";
		}

		if (pMaterial->GetTextureCount(aiTextureType_NORMALS) > 0) {
			aiString path;
			if (pMaterial->GetTexture(aiTextureType_NORMALS, 0, &path, nullptr, nullptr, nullptr, nullptr, nullptr) == AI_SUCCESS) {
				std::string fullpath = Dir + "/" + path.data;

				mNormalMaps[i] = new ModelTexture( Loader::LoadTexture(fullpath));

			}
		}

		if (pMaterial->GetTextureCount(aiTextureType_EMISSIVE) > 0) {
			aiString path;
			if (pMaterial->GetTexture(aiTextureType_EMISSIVE, 0, &path, nullptr, nullptr, nullptr, nullptr, nullptr) == AI_SUCCESS) {
				std::string fullpath = Dir + "/" + path.data;
				mEmissiveMaps[i] = new ModelTexture( Loader::LoadTexture(fullpath));
			}
		}

		if (pMaterial->GetTextureCount(aiTextureType_SPECULAR) > 0) {
			aiString path;
			if (pMaterial->GetTexture(aiTextureType_SPECULAR, 0, &path, nullptr, nullptr, nullptr, nullptr, nullptr) == AI_SUCCESS) {
				std::string fullpath = Dir + "/" + path.data;
				mSpecularMaps[i] = new ModelTexture(Loader::LoadTexture(fullpath));
			}
		}

		if (mTextures[i] == NULL) {
			mTextures[i] = diffuseDefault;
		}
		if (mNormalMaps[i] == NULL) {
			mNormalMaps[i] = normalDefault;
		}
		if (mEmissiveMaps[i] == NULL) {
			mEmissiveMaps[i] = emissiveDefault;			
		}
		if (mSpecularMaps[i] == NULL) {
			mSpecularMaps[i] = specularDefault;
		}
	}

	return ret;
}

void Mesh::LoadBones(unsigned int index, const aiMesh * pMesh, std::vector<VertexBoneData>& bones)
{
	for (unsigned int i = 0; i < pMesh->mNumBones; i++) {
		unsigned int boneIndex = 0;
		std::string boneName(pMesh->mBones[i]->mName.data);

		//std::cout << boneName << std::endl;
		if (boneMapping.find(boneName) == boneMapping.end()) {
			boneIndex = mNumofBones;
			mNumofBones++;
			BoneInfo bi;
			mBoneInfo.emplace_back(bi);
			mBoneInfo[boneIndex].boneOffset = glm::transpose(Maths::Mat4FromAiMat4(pMesh->mBones[i]->mOffsetMatrix));
			boneMapping[boneName] = boneIndex;
		}
		else {
			boneIndex = boneMapping[boneName];
		}

		for (unsigned int j = 0; j < pMesh->mBones[i]->mNumWeights; j++) {
			unsigned int vertexID = mEntries[index].baseVertex + pMesh->mBones[i]->mWeights[j].mVertexId;
			float weight = pMesh->mBones[i]->mWeights[j].mWeight;
			bones[vertexID].AddBoneData(boneIndex, weight);
		}
	}

}

// Index i of the key such that keys[i].time <= t < keys[i+1].time, or 0 when t is
// past the last key (same result as a linear scan, by binary search: keys are sorted)
template <typename Key>
static unsigned int FindKey(float animationTime, const Key* keys, unsigned int numKeys)
{
	const Key* end = keys + numKeys;
	const Key* next = std::upper_bound(keys + 1, end, animationTime,
		[](float t, const Key& key) { return t < (float)key.mTime; });
	return next == end ? 0 : (unsigned int)(next - keys) - 1;
}

unsigned int Mesh::FindPosition(float animationTime, const aiNodeAnim * pNodeAnim)
{
	return FindKey(animationTime, pNodeAnim->mPositionKeys, pNodeAnim->mNumPositionKeys);
}

unsigned int Mesh::FindRotation(float animationTime, const aiNodeAnim * pNodeAnim)
{
	return FindKey(animationTime, pNodeAnim->mRotationKeys, pNodeAnim->mNumRotationKeys);
}

unsigned int Mesh::FindScaling(float animationTime, const aiNodeAnim * pNodeAnim)
{
	return FindKey(animationTime, pNodeAnim->mScalingKeys, pNodeAnim->mNumScalingKeys);
}

void Mesh::CalcInterpolatedPos(aiVector3D & out, float animationTime, const aiNodeAnim * pNodeAnim)
{
	if (pNodeAnim->mNumPositionKeys == 1) {
		out = pNodeAnim->mPositionKeys[0].mValue;
		return;
	}

	unsigned int positionIndex = FindPosition(animationTime, pNodeAnim);
	unsigned int nextPositionIndex = (positionIndex + 1);

	float DeltaTime = (float)(pNodeAnim->mPositionKeys[nextPositionIndex].mTime - pNodeAnim->mPositionKeys[positionIndex].mTime);
	float Factor = (animationTime - (float)pNodeAnim->mPositionKeys[positionIndex].mTime) / DeltaTime;

	const aiVector3D& Start = pNodeAnim->mPositionKeys[positionIndex].mValue;
	const aiVector3D& End = pNodeAnim->mPositionKeys[nextPositionIndex].mValue;
	aiVector3D Delta = End - Start;
	out = Start + Factor * Delta;
}

void Mesh::CalcInterpolatedRot(aiQuaternion & out, float animationTime, const aiNodeAnim * pNodeAnim)
{
	if (pNodeAnim->mNumRotationKeys == 1) {
		out = pNodeAnim->mRotationKeys[0].mValue;
		return;
	}

	unsigned int RotationIndex = FindRotation(animationTime, pNodeAnim);
	unsigned int NextRotationIndex = (RotationIndex + 1);

	float DeltaTime = (float)(pNodeAnim->mRotationKeys[NextRotationIndex].mTime - pNodeAnim->mRotationKeys[RotationIndex].mTime);
	float Factor = (animationTime - (float)pNodeAnim->mRotationKeys[RotationIndex].mTime) / DeltaTime;

	const aiQuaternion& StartRotationQ = pNodeAnim->mRotationKeys[RotationIndex].mValue;
	const aiQuaternion& EndRotationQ = pNodeAnim->mRotationKeys[NextRotationIndex].mValue;

	aiQuaternion helper;
	aiQuaternion::Interpolate(helper, StartRotationQ, EndRotationQ, Factor);

	out = helper.Normalize();
}

void Mesh::CalcInterpolatedScaling(aiVector3D & out, float animationTime, const aiNodeAnim * pNodeAnim)
{
	if (pNodeAnim->mNumScalingKeys == 1) {
		out = pNodeAnim->mScalingKeys[0].mValue;
		return;
	}

	unsigned int ScalingIndex = FindScaling(animationTime, pNodeAnim);
	unsigned int NextScalingIndex = (ScalingIndex + 1);

	//cout << ScalingIndex<<endl;

	float DeltaTime = (float)(pNodeAnim->mScalingKeys[NextScalingIndex].mTime - pNodeAnim->mScalingKeys[ScalingIndex].mTime);
	float Factor = (animationTime - (float)pNodeAnim->mScalingKeys[ScalingIndex].mTime) / DeltaTime;

	const aiVector3D& Start = pNodeAnim->mScalingKeys[ScalingIndex].mValue;
	const aiVector3D& End = pNodeAnim->mScalingKeys[NextScalingIndex].mValue;
	aiVector3D Delta = End - Start;
	Delta = (Start + (Factor*Delta));
	out = Delta;
}

void Mesh::ReadNodeHierarchy(float animationTime, const aiNode * pNode, const glm::mat4 &parentTransform)
{

	std::string nodeName(pNode->mName.data);
	if (mpScene->mNumAnimations == 0) {
		return;
	}

	const aiAnimation* pAnimation = mpScene->mAnimations[0];

	glm::mat4  NodeTransformation = (Maths::Mat4FromAiMat4(pNode->mTransformation));

	const aiNodeAnim* pNodeAnim = FindNodeAnim(pAnimation, nodeName);


	if (pNodeAnim) {
		// Interpolate scaling and generate scaling transformation matrix
		aiVector3D scaling;
		CalcInterpolatedScaling(scaling, animationTime, pNodeAnim);
		glm::mat4 scalingM;

		scalingM = glm::scale(scalingM, Maths::Vec3FromAiVec3(scaling));

		// Interpolate rotation and generate rotation transformation matrix
		aiQuaternion rotationQ;
		CalcInterpolatedRot(rotationQ, animationTime, pNodeAnim);
		glm::mat4 rotationM = glm::toMat4(Maths::QuatFromAiQuat(rotationQ));

		// Interpolate translation and generate translation transformation matrix
		aiVector3D translation;
		CalcInterpolatedPos(translation, animationTime, pNodeAnim);
		glm::mat4 translationM;

		translationM = glm::translate(translationM, Maths::Vec3FromAiVec3(translation));

		// Combine the above transformations
		NodeTransformation = translationM * rotationM * scalingM;
	}

	glm::mat4 GlobalTransformation = parentTransform * NodeTransformation;

	if (boneMapping.find(nodeName) != boneMapping.end()) {
		unsigned int boneIndex = boneMapping[nodeName];
		auto aux = mGlobalInverseTransform * GlobalTransformation * mBoneInfo[boneIndex].boneOffset;
		mBoneInfo[boneIndex].finalTransform = mGlobalInverseTransform * GlobalTransformation * mBoneInfo[boneIndex].boneOffset;
	}

	for (unsigned int i = 0; i < pNode->mNumChildren; i++) {
		ReadNodeHierarchy(animationTime, pNode->mChildren[i], GlobalTransformation);
	}
}

void Mesh::BuildSkeleton()
{
	skeleton.clear();
	std::queue<std::pair<const aiNode*, int>> pending;   // node, parent index
	pending.emplace(mpScene->mRootNode, -1);
	while (!pending.empty()) {
		auto [node, parent] = pending.front();
		pending.pop();

		SkeletonNode entry;
		entry.parent = parent;
		entry.name = node->mName.C_Str();
		auto bone = boneMapping.find(entry.name);
		entry.bone = bone != boneMapping.end() ? (int)bone->second : -1;
		// Mat4FromAiMat4 gives the transpose of assimp's (row-major) matrix: transpose back,
		// as done for the bone offsets (used as is, a node's translation ended up in the
		// bottom row; harmless only for nodes without translation)
		entry.bindTransform = glm::transpose(Maths::Mat4FromAiMat4(node->mTransformation));
		skeleton.push_back(std::move(entry));

		const int index = (int)skeleton.size() - 1;
		for (unsigned int i = 0; i < node->mNumChildren; i++)
			pending.emplace(node->mChildren[i], index);
	}
}

std::vector<const aiNodeAnim*> Mesh::ChannelsPerNode(const aiAnimation* animation) const
{
	std::unordered_map<std::string, const aiNodeAnim*> byName;
	// first channel wins, as in FindNodeAnim
	for (unsigned int i = animation->mNumChannels; i-- > 0;)
		byName[animation->mChannels[i]->mNodeName.C_Str()] = animation->mChannels[i];

	std::vector<const aiNodeAnim*> channels(skeleton.size(), nullptr);
	for (size_t i = 0; i < skeleton.size(); i++) {
		auto it = byName.find(skeleton[i].name);
		if (it != byName.end())
			channels[i] = it->second;
	}
	return channels;
}

void Mesh::ComputeBoneTransforms(const aiAnimation* animation, const std::vector<const aiNodeAnim*>& channels,
	float timeInSeconds, std::vector<glm::mat4>& transforms, std::vector<glm::mat4>& globals)
{
	float ticksPerSecond = (float)(animation->mTicksPerSecond != 0 ? animation->mTicksPerSecond : 25.f);
	float timeInTicks = timeInSeconds * ticksPerSecond;
	float animationTime = fmod(timeInTicks, (float)animation->mDuration);

	globals.resize(skeleton.size());
	for (size_t i = 0; i < skeleton.size(); i++) {
		const SkeletonNode& node = skeleton[i];
		glm::mat4 nodeTransformation = node.bindTransform;

		if (const aiNodeAnim* pNodeAnim = channels[i]) {
			aiVector3D scaling;
			CalcInterpolatedScaling(scaling, animationTime, pNodeAnim);
			glm::mat4 scalingM = glm::scale(glm::mat4(1.0f), Maths::Vec3FromAiVec3(scaling));

			aiQuaternion rotationQ;
			CalcInterpolatedRot(rotationQ, animationTime, pNodeAnim);
			glm::mat4 rotationM = glm::toMat4(Maths::QuatFromAiQuat(rotationQ));

			aiVector3D translation;
			CalcInterpolatedPos(translation, animationTime, pNodeAnim);
			glm::mat4 translationM = glm::translate(glm::mat4(1.0f), Maths::Vec3FromAiVec3(translation));

			nodeTransformation = translationM * rotationM * scalingM;
		}

		// parents come first in the skeleton, so their global transform is ready
		globals[i] = node.parent < 0 ? nodeTransformation : globals[node.parent] * nodeTransformation;

		if (node.bone >= 0)
			mBoneInfo[node.bone].finalTransform = mGlobalInverseTransform * globals[i] * mBoneInfo[node.bone].boneOffset;
	}

	transforms.resize(mNumofBones);
	for (unsigned int i = 0; i < mNumofBones; i++)
		transforms[i] = mBoneInfo[i].finalTransform;
}

void Mesh::BoneTransform(float timeInSeconds, std::vector<glm::mat4>& transforms, std::string animationName)
{
	if (mpScene->mNumAnimations == 0)
		return;
	if (skeleton.empty())
		BuildSkeleton();

	const aiAnimation* animation = animationMap[animationName];
	std::vector<glm::mat4> globals;
	ComputeBoneTransforms(animation, ChannelsPerNode(animation), timeInSeconds, transforms, globals);
}

float Mesh::GetAnimationDuration(const std::string& animationName) const
{
	auto it = animationMap.find(animationName);
	return it != animationMap.end() ? (float)it->second->mDuration : 0.0f;
}

void Mesh::GetTransforms(const std::string& animationName, std::vector<glm::mat4>& result, float currentTime, bool repeat)
{
//    if(!animated){
//        result.clear();
//        cout<<mNumofBones<<endl;
//        for(int i = 0; i < mNumofBones; i++){
//            result.emplace_back(glm::mat4());
//        }
//    }
    
	float framesPerSec = FPS;
	float animationDuration = animationMap[animationName]->mDuration;

	int nOfFrames = cachedTransformations[animationName].size();

	if (repeat) {
		currentTime = fmod(currentTime, animationDuration);
	}

	int index = (int)((nOfFrames * currentTime) / animationDuration);
	index = std::clamp(index, 0, nOfFrames - 1); // currentTime == duration used to read past the end

	result = cachedTransformations[animationName][index];
}

const aiNodeAnim * Mesh::FindNodeAnim(const aiAnimation * pAnimation, std::string name)
{
	for (unsigned int i = 0; i < pAnimation->mNumChannels; i++) {
		const aiNodeAnim* pNodeAnim = pAnimation->mChannels[i];


		if (std::string(pNodeAnim->mNodeName.data) == name) {
			return pNodeAnim;
		}
	}

	return nullptr;
}

void Mesh::Clear()
{
	if (mBuffers[0] != 0) {
		glDeleteBuffers(NUMOFVBS, mBuffers);
	}
	if (VAO != 0) {
		glDeleteVertexArrays(1, &VAO);
	}
}

#undef POSITION_LOCATION    
#undef TEX_COORD_LOCATION   
#undef NORMAL_LOCATION      
#undef BONE_ID_LOCATION     
#undef BONE_WEIGHT_LOCATION 

#undef FPS 
