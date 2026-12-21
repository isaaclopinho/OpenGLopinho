/*
 * Renderer.h
 *
 * Draws the static and animated entities with lighting and shadows.
 */

#ifndef RENDERER_H_
#define RENDERER_H_

#include <string>
#include <unordered_map>
#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

#include "AnimatedShader.h"
#include "Entity.h"
#include "Light.h"
#include "Mesh.h"
#include "ModelTexture.h"
#include "RawModel.h"

// TODO
/*
array de entidades ordenadas pelo eixo Z.
*/

class Renderer {
public:
	AnimatedShader* shader;
	Renderer(AnimatedShader* shader, glm::mat4 projectionMatrix);
	void Render(std::vector<Entity*> entities);
	void BindAttributes();
	void UnbindAttributes();
	void PrepareInstance(Entity* go);
};

#endif /* RENDERER_H_ */
