//
//  BossState.h
//  OpenGLopinho2
//
//  Created by Gabriel Mota Araújo on 08/07/18.
//  Copyright © 2018 Gabriel Mota Araújo. All rights reserved.
//

#define MAXBARRA 0.2
#define BARRAX -0.5
#define BARRAY 0.87
#define BARRABOSSX 0.5
#define BARRABOSSY 0.87

#pragma once
#ifdef __APPLE__
#include <SDL2/SDL.h>
#else
#include <SDL.h>
#endif
#include <glm/glm.hpp>
#include "../Game.h"
#include "../State.h"
#include "../GameCamera.h"
#include "../Loader.h"
#include "../MasterRenderer.h"
#include "../GUITexture.h"
#include "../GUIRenderer.h"
#include "../Mesh.h"
#include "../Movie.h"
#include "../GameObject.h"
#include "../Renderer.h"
#include "../Light.h"
#include "../InputManager.h"
#include <glm/gtx/rotate_vector.hpp>
#include "../ParticleSystem.h"
#include "Player.h"
#include <btBulletDynamicsCommon.h>
#include "../GameObjectTest.h"
#include "../ShadowFrameBuffer.h"
#include "../Fbo.h"
#include "../PostProcessing.h"
#include "../PhysicsObject.h"
#include "../PhysicsWorld.h"
//#include "Enemy.h"
#include <glm/gtx/vector_angle.hpp>
#include "Hitbox.h"
#include "Boss.h"

//bool callBackFunc(btManifoldPoint& cp, const btCollisionObject* colObj0, int partId0, int index0, const btCollisionObject* colObj1, int partId1, int index1){
//
//    // colisões de objetos com flag 4 são tratadas aqui.
//
//    return false;
//}

class BossState : public State {
    
    ShadowFrameBuffer sfb;
    
    Fbo * fbo;
    PhysicsObject* ground = nullptr;
    Fbo * output;
    PostProcessing * pp;
    
    std::vector<GUITexture> GUITextures;
    GUIRenderer guirenderer = GUIRenderer();
    
	std::vector<PointLight> pt = {
        PointLight(glm::vec3(-4, 0, 20),        13,        glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f),
        PointLight(glm::vec3(1, 0, -10),        13,        glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f),
        PointLight(glm::vec3(0, -1, -10),    13,        glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f),
        PointLight(glm::vec3(0, -2, 10),        13,        glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f,    glm::vec3(1, 1,1)*0.0f)
    };
    
    
    
    glm::vec3 pos = glm::vec3(-2.0, 400.0, -1.0);
    
    DirectionalLight direct = DirectionalLight(pos, glm::vec3(1, 1, 1)*0.0f, glm::vec3(1, 1, 1)*0.6f, glm::vec3(1, 1, 1)*0.6f);
    
    Camera camera = Camera();
    
    SpotLight sl = SpotLight(camera.position, glm::vec3(0, 0, -1), 13, glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(17.5f)), glm::vec3(1, 1, 1)*1.0f, glm::vec3(1, 1, 1)*1.0f, glm::vec3(1, 1, 1)*0.0f);
    
    
    Player* player;
    std::vector<btRigidBody> rigidBodies;
    
	std::unique_ptr<AudioSource> bossMusic;
    
public:
    PhysicsWorld phyWorld;
    Boss* boss;
    
    BossState() : sfb(2048,2048), phyWorld(){
        Game::GetInstance()->BeginLoading();
		MasterRenderer::GetInstance().resetParticles();
        //Shadows and PostProcessing
        fbo = new Fbo(Game::GetInstance()->WIDTH, Game::GetInstance()->HEIGHT);
        output = new Fbo(Game::GetInstance()->WIDTH, Game::GetInstance()->HEIGHT, 1);
        pp = new PostProcessing();
        pp->init();
        MasterRenderer::GetInstance().usingShadow = true;
		MasterRenderer::GetInstance().it = 1;
        
        //Initialize Physics
        //temporary physics ground for testing purposes
        
        ground = new PhysicsObject(0, PhysicsShape::Box, btVector3(0, 0, 0), btVector3(0, 0, 0), btVector3(200, 1, 1000), btVector3(0, 0, 0), new Entity(Loader::LoadModel("res/Models/plane.dae"), glm::vec3(0, 1, 0), glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1) * 3000.0f, "", true));
        ground->entity->scale/=8;
		
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Rua/rua.dae"), glm::vec3(0, 0, 0), glm::vec3(-90, 0, 0), glm::vec3(1500, 1500, 1500), "", true)));


        ground->type = "Floor";
        phyWorld.addPhysicsObject(ground, COL_FLOOR);
        player = Player::getInstance();
        SDL_SetRelativeMouseMode(SDL_TRUE); // the mouse turns the camera
        player->setPosition(btVector3(0,1,0));
        AddGameObject(player);
        
        camera.distanceFromTarget = 20;
        camera.pitch = 12;
        camera.vDist = -20;
        camera.angleAroundTarget = 180;
        phyWorld.addPhysicsObject(player, COL_PLAYER, COL_FLOOR | COL_WALL | COL_ENEMY | COL_BOSS | COL_TRIGGER_ENEMY);
        //BOX debugdraw
//        Entity* box = new Entity(Loader::LoadModel("res/Models/cube.obj"), glm::vec3(0, 10, 40), glm::vec3(0, 0, 0), vec3(5,8,5), "", true);
        Hitbox* playerHitbox = new Hitbox(btVector3(0,10,40), btVector3(0,0,0), btVector3(5,8,5));
        playerHitbox->owner = player;
        phyWorld.addPhysicsObject(playerHitbox, COL_TRIGGER_PLAYER, COL_ENEMY | COL_BOSS);
        AddGameObject(playerHitbox);

        player->limitZ = glm::vec2(-700, 700);
        player->limitX = glm::vec2(-500, 500);
        
        
        boss = new Boss(0, PhysicsShape::Box, btVector3(0,0,0), new Entity(Loader::LoadModel("res/boss/boss.dae"), glm::vec3(0,10,200), glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1)*32.0f, "Main", true));
        boss->entity->scale/=8;
        phyWorld.addPhysicsObject(boss, COL_BOSS, COL_FLOOR | COL_WALL | COL_PLAYER | COL_TRIGGER_PLAYER | COL_ENEMY);
        
        AddGameObject(boss);
        
        //HUD
        
		GLuint teste = Loader::LoadTexture("res/GUI/barra_energia.png");
		GUITextures.emplace_back(GUITexture(teste, glm::vec2(-0.40, 0.77), glm::vec2(450.0 / 1280.0, 28.0 / 720.0)));

		GLuint teste2 = Loader::LoadTexture("res/GUI/Gui_Player.png");
		GUITextures.emplace_back(GUITexture(teste2, glm::vec2(BARRAX, 0.77), glm::vec2(620.0 / 1280.0, 168.0 / 720.0)));

		GLuint teste3 = Loader::LoadTexture("res/GUI/barra_energia_boss.png");
		GUITextures.emplace_back(GUITexture(teste3, glm::vec2(0, -0.88), glm::vec2(682.0 / 1280.0, 26.0 / 720.0)));

		GLuint teste4 = Loader::LoadTexture("res/GUI/Gui_Boss.png");
		GUITextures.emplace_back(GUITexture(teste4, glm::vec2(0, -0.88), glm::vec2(720.0 / 1280.0, 48.0 / 720.0)));
        
		bossMusic = std::make_unique<AudioSource>("res/music/boss.wav", true, false);
		bossMusic->Play();
        Game::GetInstance()->EndLoading();
    };
    
	~BossState() override {
		phyWorld.removePhysicsObject(player);
		phyWorld.removePhysicsObject(ground);
		delete ground;
		fbo->cleanUp(); output->cleanUp(); pp->cleanUp();
		delete fbo; delete output; delete pp;
	}
	bool CanPause() const override { return true; }
    
    void Update(float dt) override {
        float delta = dt;
		CollectRemoved([this](GameObject* go) {
			if (auto* body = dynamic_cast<PhysicsObject*>(go))
				phyWorld.removePhysicsObject(body);
		});
        for (auto & gameObject : gameObjects) {
            gameObject->Update(dt);
        }

		if (boss->morto) {
			bossMusic->Stop();
			Movie::playfile("res/videos/final.ogv", Game::GetInstance()->window, Game::GetInstance()->renderer);
			Game::GetInstance()->ReturnToMenu(); // back to the menu (it used to quit)
			return;
		}
        
        phyWorld.updateWorld(dt);
        
        
        if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_m)) {
            Shoot();
        }
        
        if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_o)){
            //mata o boss
            boss->RecieveDamage(10000);
        }
        
        if(boss->atira){
            Shoot();
        }
        
        
        if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_v)){
            camera.EnableShake();
        }
        if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_b)){
            camera.DisableShake();
        }
        
        if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_p)) {
            std::cout << player->entity.position.x <<" " << player->entity.position.y << " " << player->entity.position.z << std::endl;
        }
        
        //        glm::vec3 newPos = glm::vec3(player->entity.position.x, player->entity.position.y + 10, player->entity.position.z + 7);
        glm::vec3 newPos = Maths::bulletToGlm((player->getWorldRotation().normalized() * 3) + player->getWorldPosition());
        //        glm::vec3 newPos = transform1.
        
        glm::vec3 newRot = glm::vec3(player->entity.rotation.x, player->entity.rotation.y, player->entity.rotation.z);
        
        //        std::cout << "newrot: " << newRot.x << " " <<newRot.y << " " << newRot.z << endl;
        
        //        attackBoxPlayer->setPosition((player->getWorldPosition()+btVector3(0,5,0)) + Maths::glmToBullet(player->getForwardVector()*10.0f));
        //        attackBoxplayer->getWorldRotation().normalized();
        //attackBoxPlayer->SetRotation(Maths::glmToBullet(newRot));
        //attackBoxPlayer->SetRotation(player->getWorldRotation());
        //attackBoxPlayer->entity->position = newPos;
        //attackBoxPlayer->entity->rotation = newRot;
        //printf("%f, %f, %f\n", player->getPlayerRot().x, player->getPlayerRot().y, player->getPlayerRot().z);
        
		// third-person camera; the player moves relative to it
		camera.UpdateThirdPerson(dt, player->entity.position, player->getPlayerRot().z, player->CameraFollowAmount());
		player->SetCameraForward(camera.GroundForward());
		if (player->ConsumeHitConfirm())
			camera.Shake(0.18f, 0.5f);
        
        if(Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_h)){
            player->LoseHP(10, btVector3(0,0,0));
        }
        
        UpdateHP();
    };
    
    void UpdateHP(){
		GUITextures[0].scale = glm::vec2((player->GetHP() <= 0) ? 0 : (float)(player->GetHP()) / (float)(player->GetMaxHP()) * (450.0 / 1280.0), 28.0 / 720.0);
		GUITextures[0].position = glm::vec2(-0.40 - ((450.0 / 1280.0)*(1 - ((float)(player->GetHP()) / (float)(player->GetMaxHP())))), 0.77);

		GUITextures[2].scale = glm::vec2((boss->GetHP() <= 0) ? 0 : (float)(boss->GetHP()) / (float)(boss->GetMaxHP()) * (682.0 / 1280.0), 26.0 / 720.0);
		GUITextures[2].position = glm::vec2( ((682.0 / 1280.0)*(1 - ((float)(boss->GetHP()) / (float)(boss->GetMaxHP())))), -0.88);

    }
    
    void InstantiateEnemy(glm::vec3 pos){
        Enemy *inimigo = new Enemy(100, PhysicsShape::Box, btVector3(0,0,0), new Entity(Loader::LoadModel("res/Models/pet-01.dae"), pos, glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1)*4.0f, "IdleRight", true));
        phyWorld.addPhysicsObject(inimigo, COL_ENEMY, COL_FLOOR | COL_WALL | COL_PLAYER);
        AddGameObject(inimigo);
        Entity* box = new Entity(Loader::LoadModel("res/boss/cube.obj"), glm::vec3(0, 10, 40), glm::vec3(0, 0, 0), glm::vec3(5,4,5), "", true);
        Hitbox* enemyHitbox = new Hitbox(btVector3(0,10,40), btVector3(0,0,0), btVector3(5,4,5), box);
        enemyHitbox->owner = inimigo;
        phyWorld.addPhysicsObject(enemyHitbox, COL_ENEMY, COL_PLAYER);
        AddGameObject(enemyHitbox);
        
        
    }
    
    void Shoot(){
        
        btVector3 ownerPos = boss->getWorldPosition();
        ownerPos.setY(ownerPos.getY()+20);
		ownerPos.setZ(ownerPos.getZ() - 5);
        
        PhysicsObject *projectile = new PhysicsObject(10, PhysicsShape::Box, btVector3(0,0,0), new Entity(Loader::LoadModel("res/boss/cube.dae"), Maths::bulletToGlm(Maths::glmToBullet(boss->getForwardVector()) * 40.0f + ownerPos), glm::vec3(0, 0, 0), glm::vec3(1, 1, 1) * 5.0f, "", true));
        projectile->type = "Projectile";
        phyWorld.addPhysicsObject(projectile, COL_ENEMY, COL_FLOOR | COL_WALL | COL_PLAYER | COL_TRIGGER_PLAYER | COL_BOSS);
        AddGameObject(projectile);
        projectile->toggleContact(false);
        projectile->toggleGravity(false);
//        std::cout << "forward: " << boss->getForwardVector().x << " " << boss->getForwardVector().y << " " << boss->getForwardVector().z << endl;
        projectile->applyForce((player->getWorldPosition() - ownerPos).normalized() * 1000.0f);
    }
    
    void Render() override {
        
        for (auto & gameObject : gameObjects) {
            gameObject->Render();
        }
        
        sfb.Update(player->entity.position, direct.direction, camera.GroundForward()); // shadow area follows the player
        sfb.renderSceneOnBuffer();
        sfb.bindShadowMap();
        fbo->bindFrameBuffer(); //comentar pra rodar no mac
        
        MasterRenderer::GetInstance().render(sl, pt, direct, camera);
        
         fbo->unbindFrameBuffer(); //comentar pra rodar no mac
         fbo->resolveToFbo(*output); //comentar pra rodar no mac
         pp->doPostProcessing(output->colourTexture); //comentar pra rodar no mac
        
        guirenderer.render(GUITextures);
    };
};
