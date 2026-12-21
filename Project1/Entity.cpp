#include "Entity.h"
#include "Debug.h"

void Entity::Translate(glm::vec3 pos)
{
	position += pos;
}

void Entity::Rotate(glm::vec3 rot)
{
	rotation += rot;
}

//float Entity::getTextureXOffset()
//{
//	int column = textureIndex % model.texture.rows;
//	return (float)column/(float)model.texture.rows;
//}
//
//float Entity::getTextureYOffset()
//{
//	int rows = textureIndex / model.texture.rows;
//	return (float)rows / (float)model.texture.rows;
//}

Entity::Entity(Mesh * m, glm::vec3 p, glm::vec3 r, glm::vec3 s, std::string startAnimation, bool loopAnimation) : mesh(m), position(p), rotation(r), scale(s), time(0), currentAnimation(startAnimation), loopAnimation(loopAnimation)/*, anim(m, "Run", true)*/
{
}

Mesh* Entity::GetMesh()
{
	return mesh;
}

void Entity::Update(float dt)
{

	time += dt * playbackSpeed;
	if (!mesh->animated)
		return;

	mesh->GetTransforms(currentAnimation, transforms, time, loopAnimation);

	if (blendElapsed < blendDuration) {
		previousTime += dt * previousSpeed;
		blendElapsed += dt;
		mesh->GetTransforms(previousAnimation, previousTransforms, previousTime, previousLoop);
		const float a = glm::smoothstep(0.0f, 1.0f, blendElapsed / blendDuration);
		const size_t n = std::min(transforms.size(), previousTransforms.size());
		for (size_t i = 0; i < n; i++)
			transforms[i] = previousTransforms[i] * (1.0f - a) + transforms[i] * a;
	}
}

float Entity::AnimationDuration() const
{
	return mesh->GetAnimationDuration(currentAnimation);
}

float Entity::NormalizedTime() const
{
	const float duration = AnimationDuration();
	if (duration <= 0)
		return 0;
	return loopAnimation ? std::fmod(time, duration) / duration : std::min(time / duration, 1.0f);
}

bool Entity::AnimationFinished() const
{
	return !loopAnimation && time >= AnimationDuration();
}

std::vector<glm::mat4> Entity::GetTransforms()
{
	return transforms;
}
void Entity::ChangeAnimation(std::string newAnimation, bool loops, float blendDuration)
{
	if (blendDuration > 0 && mesh->animated && !currentAnimation.empty() && currentAnimation != newAnimation) {
		previousAnimation = currentAnimation;
		previousTime = time;
		previousSpeed = playbackSpeed;
		previousLoop = loopAnimation;
		blendElapsed = 0;
		this->blendDuration = blendDuration;
	} else {
		this->blendDuration = 0;
	}
	loopAnimation = loops;
	currentAnimation = newAnimation;
	time = 0;
}
/*
Entity::Entity(glm::vec3 position, glm::vec3 rotation, float scale, int textureIndex) : position(position), rotation(rotation), scale(scale), textureIndex(textureIndex)
{
	//"GameObject Position", position.x, position.y, position.z);
	//"GameObject Rotation", rotation.x, rotation.y, rotation.z);
	//"GameObject Scale", scale);

	//"GameObject Model", model.rawModel.vaoID, model.rawModel.vertexCount, model.texture.textureID);
}*/

Entity::~Entity()
= default;
