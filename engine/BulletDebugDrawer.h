/*
 * BulletDebugDrawer.h
 *
 * Draws Bullet's debug lines (collision shapes) with OpenGL.
 */

#ifndef BULLETDEBUGDRAWER_H_
#define BULLETDEBUGDRAWER_H_

#include <GL/glew.h>
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>

class BulletDebugDrawer : public btIDebugDraw {
	int debugMode;

public:
	BulletDebugDrawer();

	void drawLine(const btVector3& from, const btVector3& to, const btVector3& color) override;

	void drawContactPoint(const btVector3& pointOnB, const btVector3& normalOnB, btScalar distance, int lifeTime, const btVector3& color) override;

	void reportErrorWarning(const char* warningString) override;

	void draw3dText(const btVector3& location, const char* textString) override;

	void setDebugMode(int debugMode) override;

	int getDebugMode() const override { return debugMode; }
};

#endif /* BULLETDEBUGDRAWER_H_ */
