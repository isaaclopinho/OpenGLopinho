#define MAXBARRA 0.2
#define BARRAX -0.5
#define BARRAY 0.6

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
#include "Enemy.h"
#include <glm/gtx/vector_angle.hpp>
#include "Hitbox.h"
#include "../GameSrc/BossState.h"

//bool callBackFunc(btManifoldPoint& cp, const btCollisionObject* colObj0, int partId0, int index0, const btCollisionObject* colObj1, int partId1, int index1){
//
//    // colisões de objetos com flag 4 são tratadas aqui.
//
//    return false;
//}

class LevelState : public State {

	float h = 10;

	std::vector<glm::vec3> posEnemies = {
		glm::vec3(20, h, -100),
		
		glm::vec3(0, h, 0),
		glm::vec3(-30, h, 20),

		glm::vec3(26, h, 160),
		glm::vec3(-34, h, 280),
		
		glm::vec3(30, h, 360),
		glm::vec3(0, h, 420),
		glm::vec3(-30, h, 520),

	};


	int enemiesCount = posEnemies.size();
	bool portal = false;

	float distanciaPerigo = 0;


	ShadowFrameBuffer sfb;

	Fbo * fbo;
	Fbo * output;
	PostProcessing * pp;
    
    std::vector<GUITexture> GUITextures;
    GUIRenderer guirenderer = GUIRenderer();

	std::vector<PointLight> pointLights;

	ParticleSystem *ps;
	ParticleTexture *smokeTexture = nullptr;

	glm::vec3 pos = glm::vec3(-2.0, 400.0, -1.0);

	DirectionalLight direct = DirectionalLight(pos, glm::vec3(1, 1, 1)*0.4f, glm::vec3(1, 1, 1)*0.4f, glm::vec3(1, 1, 1)*0.4f);

	Camera camera = Camera();

	SpotLight sl = SpotLight(camera.position, glm::vec3(0, 0, -1), 13, glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(17.5f)), glm::vec3(1, 1, 1)*1.0f, glm::vec3(1, 1, 1)*1.0f, glm::vec3(1, 1, 1)*0.0f);

	
	Player* player;
	std::vector<btRigidBody> rigidBodies;

	PhysicsObject* ground;

	std::string musics[2] = {
		"res/music/street.wav",
	};

	std::unique_ptr<AudioSource> street;
	std::unique_ptr<AudioSource> buildups[6];
	std::unique_ptr<AudioSource> combat_taikos[5];
	std::unique_ptr<AudioSource> combat;
	std::unique_ptr<AudioSource> combat_end;
	bool firstUpdate;
	bool enteredCombat, killedEveryone;
	float buildupCompassTimer;
	float attackTaikoCompassTimer;
	int currentTaiko;

public:
    PhysicsWorld phyWorld;
    
    
	LevelState() : sfb(2048,2048), phyWorld(){
		Game::GetInstance()->BeginLoading();
		smokeTexture = new ParticleTexture(Loader::LoadTexture("res/smoke.png"), 8 , false);
		ps = new ParticleSystem(*smokeTexture, 3, 12, 0.1f, 8);
		ps->type = 1;
		//ps = new ParticleSystem()
		//Shadows and PostProcessing
		fbo = new Fbo(Game::GetInstance()->WIDTH, Game::GetInstance()->HEIGHT);
		output = new Fbo(Game::GetInstance()->WIDTH, Game::GetInstance()->HEIGHT, 1);
		pp = new PostProcessing();
		pp->init();
		MasterRenderer::GetInstance().usingShadow = true;
		MasterRenderer::GetInstance().it = 0.4f;


		//Initialize Physics
		//temporary physics ground for testing purposes
        
        //(mass, shape, position, rotation, scale, inercia, entity);
    	ground = new PhysicsObject(0, PhysicsShape::Box, btVector3(0, 0, 0), btVector3(0, 0, 0), btVector3(200, 1, 1000), btVector3(0, 0, 0), new Entity(Loader::LoadModel("res/Rua/rua.dae"), glm::vec3(0, 1, 0), glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1) * 900.0f, "", true));
		
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Rua/rua.dae"), glm::vec3(0, 0, 0), glm::vec3(-90, 0, 0), glm::vec3(1500, 1500, 1500), "", true)));
				
		
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_degrau/casa_degrau.dae"), glm::vec3(73, -2, -51), glm::vec3(0, 90, 0), 10.5f *glm::vec3(1.35f, 1, 1), "", true)));

		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(70, 29.5f, 0), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(71, 0, 74), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(70, 29.5f, 153), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(70, 29.5f, 221), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(71, 0, 288), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(70, 29.5f, 356), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_quarto/casa_quarto.dae"), glm::vec3(86, -3, 418), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(69, 29.5f, 485), glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(71, 0, 549), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));

		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(-71, 0, -37), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 30), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_quarto/casa_quarto.dae"), glm::vec3(-86, -3, 110), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 175), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_degrau/casa_degrau.dae"), glm::vec3(-73, -2, 226), glm::vec3(0, -90, 0), 10.5f *glm::vec3(1.5f, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(-71, 0, 292), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_quarto/casa_quarto.dae"), glm::vec3(-86, -3, 372), glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 435), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(-71, 0, 503.8f), glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 568), glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));

		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(65, 0, 29.95), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1) , "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(61, 0, 188.76), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1) , "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(60, 0, 325.656), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(60, 0, 456.175), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(65, 0, 598.802), glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));

		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-65, 0, 1.4), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-57, 0, 144.7), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-57, 0, 248.821), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-58, 0, 408.41), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-63, 0, 536.892), glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));

		


		glm::vec3 offset = glm::vec3(0,0,680);
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/muro/muro.dae"), glm::vec3(0, 0, -120) - offset, glm::vec3(0, 0, 90), glm::vec3(50, 100, 20), "", true)));

		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_degrau/casa_degrau.dae"), glm::vec3(73, -2, -51)-offset, glm::vec3(0, 90, 0), 10.5f *glm::vec3(1.35f, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(70, 29.5f, 0) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(71, 0, 74) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_quarto/casa_quarto.dae"), glm::vec3(86, -3, 153) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(70, 29.5f, 221) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(71, 0, 288) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(70, 29.5f, 356) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_quarto/casa_quarto.dae"), glm::vec3(86, -3, 418) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(69, 29.5f, 485) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(71, 0, 549) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(-71, 0, -37) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 30) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_quarto/casa_quarto.dae"), glm::vec3(-86, -3, 110) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 175) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_degrau/casa_degrau.dae"), glm::vec3(-73, -2, 226) - offset, glm::vec3(0, -90, 0), 10.5f *glm::vec3(1.5f, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(-71, 0, 292) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_quarto/casa_quarto.dae"), glm::vec3(-86, -3, 372) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 435) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) *  26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_estrutura/casa_estrutura.dae"), glm::vec3(-71, 0, 503.8f) - offset, glm::vec3(0, -90, 0), glm::vec3(1, 1, 1) * 13.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/casa_01/casa-01.dae"), glm::vec3(-70, 29.5f, 568) - offset, glm::vec3(0, 90, 0), glm::vec3(1, 1.4f, 1) * 26.0f, "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(65, 0, 29.95) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(61, 0, 188.76) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(60, 0, 325.656) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(60, 0, 456.175) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(65, 0, 598.802) - offset, glm::vec3(-90, 0, -90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-65, 0, 1.4) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-57, 0, 144.7) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-57, 0, 248.821) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-58, 0, 408.41) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));
		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Poste/poste.dae"), glm::vec3(-63, 0, 536.892) - offset, glm::vec3(-90, 0, 90), glm::vec3(1, 1, 1), "", true)));

		AddGameObject(new GameObjectTest(Entity(Loader::LoadModel("res/Piramide/piramide.dae"), glm::vec3(0, 195, 850), glm::vec3(0, 180, 0), glm::vec3(1, 1, 1) * 2.0f, "", true)));

		glm::vec3 offset2 = glm::vec3(24, 0, 0);

		std::vector<glm::vec3> posPostes = {
			glm::vec3(65, 0, 29.95) - offset2,
			glm::vec3(61, 0, 188.76) - offset2,
			glm::vec3(60, 0, 325.656) - offset2,
			glm::vec3(60, 0, 456.175) - offset2,
			glm::vec3(65, 0, 598.802) - offset2,
			glm::vec3(-65, 0, 1.4)+ offset2,
			glm::vec3(-57, 0, 144.7)+ offset2,
			glm::vec3(-57, 0, 248.821) + offset2,
			glm::vec3(-58, 0, 408.41) + offset2,
			glm::vec3(-63, 0, 536.892) + offset2,
			glm::vec3(65, 0, 29.95) - offset - offset2,
			glm::vec3(61, 0, 188.76) - offset -offset2,
			glm::vec3(60, 0, 325.656) - offset - offset2,
			glm::vec3(60, 0, 456.175) - offset - offset2,
			glm::vec3(65, 0, 598.802) - offset - offset2,
			glm::vec3(-65, 0, 1.4) - offset + offset2,
			glm::vec3(-57, 0, 144.7) - offset + offset2,
			glm::vec3(-57, 0, 248.821) - offset+ offset2,
			glm::vec3(-58, 0, 408.41) - offset+ offset2,
			glm::vec3(-63, 0, 536.892) - offset + offset2
		};

		for (auto posPoste : posPostes) {	
			
				pointLights.emplace_back(PointLight(posPoste, 160, glm::vec3(1, 0, 0) * 1.0f, glm::vec3(1, 1, 1), glm::vec3(1, 1, 1)));

		}



        ground->type = "Floor";
        phyWorld.addPhysicsObject(ground, COL_FLOOR);
		player = Player::getInstance();
		player->ResetForNewLevel(btVector3(0, 1, -700)); // a new game starts here
		SDL_SetRelativeMouseMode(SDL_TRUE); // the mouse turns the camera
		player->limitZ = glm::vec2(-700, 720);
		player->limitX = glm::vec2(-50, 50);

		AddGameObject(player);
		
		camera.distanceFromTarget = 20;
		camera.pitch = 12;
		camera.vDist = -20;
		camera.angleAroundTarget = 180;
        phyWorld.addPhysicsObject(player, COL_PLAYER, COL_FLOOR | COL_WALL | COL_ENEMY | COL_TRIGGER_ENEMY);
        //(mass, shape, position, rotation, scale, inercia, entity);
        //BOX debugdraw
//        Entity* box = new Entity(Loader::LoadModel("res/Models/cube.obj"), glm::vec3(0, 10, 40), glm::vec3(0, 0, 0), vec3(5,4,5), "", true);
        Hitbox* playerHitbox = new Hitbox(btVector3(0,10,40), btVector3(0,0,0), btVector3(5,8,5));
        playerHitbox->owner = player;
        phyWorld.addPhysicsObject(playerHitbox, COL_TRIGGER_PLAYER, COL_ENEMY | COL_BOSS);
        AddGameObject(playerHitbox);
        
		for(auto posEnemie : posEnemies)
			InstantiateEnemy(posEnemie);

//        InstantiateEnemy(vec3(10, 10, 20));

        //HUD

		GLuint teste = Loader::LoadTexture("res/GUI/barra_energia.png");
		GUITextures.emplace_back(GUITexture(teste, glm::vec2(-0.40, 0.77), glm::vec2(450.0 / 1280.0, 28.0 / 720.0)));

		GLuint teste2 = Loader::LoadTexture("res/GUI/Gui_Player.png");
		GUITextures.emplace_back(GUITexture(teste2, glm::vec2(BARRAX, 0.77), glm::vec2(620.0 / 1280.0, 168.0 / 720.0)));
     //   GLuint teste3 = Loader::LoadTexture("res/GUI/lg3.png");
       // GUITextures.emplace_back(GUITexture(teste3, vec2(-0.85,0.8), vec2(0.15,0.2)));

		street = std::make_unique<AudioSource>("res/music/street.wav", true, false); street->SetGain(1); street->Play();
		for (int i = 0; i < 6; ++i) {
			char buildupFile[100];
			sprintf(buildupFile, "res/music/buildup %d.wav", i+1);
			buildups[i] = std::make_unique<AudioSource>(buildupFile, true, false);
			buildups[i]->SetGain(0);
		}
		for (int i = 0; i < 5; ++i) {
			char taikoFile[100];
			sprintf(taikoFile, "res/music/combatTaiko%d.wav", i+1);
			combat_taikos[i] = std::make_unique<AudioSource>(taikoFile, true, false);
			combat_taikos[i]->SetGain(0);
		}
		combat = std::make_unique<AudioSource>("res/music/combat.wav", true, false);
		combat_end = std::make_unique<AudioSource>("res/music/combatTaikoEnd.wav", false, false);
		enteredCombat = killedEveryone = false;
		buildupCompassTimer = 0;
		attackTaikoCompassTimer = 0;
		currentTaiko = 0;
		firstUpdate = true;
		Game::GetInstance()->EndLoading();
	};
	~LevelState() override {
		// the player (a singleton) and the ground are not in the state's object list
		phyWorld.removePhysicsObject(player);
		phyWorld.removePhysicsObject(ground);
		delete ground;
		fbo->cleanUp(); output->cleanUp(); pp->cleanUp();
		delete fbo; delete output; delete pp; delete ps; delete smokeTexture;
	}
	bool CanPause() const override { return true; }

	void Update(float dt) override {
		if(portal)
		ps->Update(dt, glm::vec3(0, 0, player->limitZ.y - 10));

		MasterRenderer::GetInstance().updateAllParticles(dt, camera);

		bool buildupCompassEnd = false;
		bool taikoCompassEnd = false;
		if (firstUpdate) {
			buildupCompassTimer = 0;
			attackTaikoCompassTimer = 0;
			for (const auto & buildup : buildups)
				buildup->Play();
			firstUpdate = false;
		}
		else {
			buildupCompassTimer += dt;
			if (buildupCompassTimer > 1.844*2) {
				buildupCompassTimer -= 1.844*2;
				buildupCompassEnd = true;
			}
			attackTaikoCompassTimer += dt;
			if (attackTaikoCompassTimer > 4.304) {
				attackTaikoCompassTimer -= 4.304;
				taikoCompassEnd = true;
			}
		}

		street->Update(dt);
		for (const auto & buildup : buildups)
			buildup->Update(dt);
		for (const auto & combat_taiko : combat_taikos)
			combat_taiko->Update(dt);
		combat->Update(dt);
		combat_end->Update(dt);

		distanciaPerigo = glm::clamp(posEnemies[0].z - player->entity.position.z, 0.0f, 700.0f);

		if (!enteredCombat) {
			float maxDist = 500, minDist = 200;
			float percentage = 1 - (distanciaPerigo - minDist) / (maxDist - minDist);
			if (distanciaPerigo > maxDist) {
				street->SetGain(1);
				for (const auto & buildup : buildups)
					buildup->SetGain(0);
			}
			else if (distanciaPerigo > minDist) {
				street->SetGain((1 - percentage));
				for (const auto & buildup : buildups)
					buildup->SetGain(0);
				for (int i = 0; i < 6; ++i) {
					if (percentage < (i+1) / 6.0) {
						buildups[i]->SetGain(1);
						break;
					}
				}
			}
			else if (!firstUpdate and distanciaPerigo < minDist / 2 && buildupCompassEnd) {
				enteredCombat = true;
				street->FadeOut();
				for (const auto & buildup : buildups)
					buildup->Stop();
				for (const auto & combat_taiko : combat_taikos)
					combat_taiko->Play();
				combat->Play();
				combat_taikos[0]->SetGain(1);
				currentTaiko = 0;
			}
		}
		else if (!killedEveryone) {
			float enemyPercentage = (float)enemiesCount / (float)posEnemies.size();
			int k = 4;
			for (int step = 1; step <= 5; step++) {
				if (enemyPercentage <= step * 0.2f + 1e-4f) {
					if (currentTaiko != k && taikoCompassEnd) {
						combat_taikos[currentTaiko]->FadeOut(0.5);
						combat_taikos[k]->FadeIn(1, 0.5);
						currentTaiko = k;
					}
					break;
				}
				--k;
			}
			if (enemiesCount <= 0) {
				killedEveryone = true;
				combat_taikos[currentTaiko]->FadeOut();
				combat->FadeOut();
				street->FadeIn(1, 3);
				combat_end->Play();
			}
		}

		if (enemiesCount <= 0 && !portal) {
			portal = true;
			//cout << "ativaPortal" << endl;
		}
		if(portal)
			if (player->entity.position.z >= player->limitZ.y-10 && player->entity.position.x >= -10 && player->entity.position.x <= 10) {
				{
					
					phyWorld.removePhysicsObject(player);
					InputManager::GetInstance().ResetState();
					Game::GetInstance()->AddState(new BossState()); //bug no boss
					street->Stop();
					for (const auto & buildup : buildups)
						buildup->Stop();
					for (const auto & combat_taiko : combat_taikos)
						combat_taiko->Stop();
					combat->Stop();
					combat_end->Stop();
				}

			//chama proxima cena
		}


		
		if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_o)) {

			for (int i = gameObjects.size() - 1; i >= 0; i--) {
				if (gameObjects[i]->type == "Enemy")
					((Enemy*)gameObjects[i])->remove = true;
			}
		}

		float delta = dt;
		CollectRemoved([this](GameObject* go) {
			if (go->type == "Enemy")
				enemiesCount--;
			if (auto* body = dynamic_cast<PhysicsObject*>(go))
				phyWorld.removePhysicsObject(body);
		});
		for (auto & gameObject : gameObjects) {
			gameObject->Update(dt);
        }

        phyWorld.updateWorld(dt);
        


		if (Game::GetInstance()->IsDevMode() && InputManager::GetInstance().KeyPress(SDLK_p)) {
			std::cout << player->entity.position.x <<" " << player->entity.position.y << " " << player->entity.position.z << " yaw=" << player->getPlayerRot().z << " cam=" << camera.angleAroundTarget << std::endl;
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
	}
    
    void InstantiateEnemy(glm::vec3 pos){
        Enemy *inimigo = new Enemy(100, PhysicsShape::Box, btVector3(0,0,0), new Entity(Loader::LoadModel("res/pet-01/pet-01.dae"), pos, glm::vec3(-90, 0, 0), glm::vec3(1, 1, 1)*4.0f, "IdleRight", true));
        phyWorld.addPhysicsObject(inimigo, COL_ENEMY, COL_FLOOR | COL_WALL | COL_PLAYER | COL_TRIGGER_PLAYER);
        		AddGameObject(inimigo);
//        Entity* box = new Entity(Loader::LoadModel("res/Models/cube.obj"), glm::vec3(0, 10, 40), glm::vec3(0, 0, 0), vec3(5,4,5), "", true);
//        Hitbox* enemyHitbox = new Hitbox(btVector3(0,10,40), btVector3(0,0,0), btVector3(8,8,8),box);
        Hitbox* enemyHitbox = new Hitbox(btVector3(0,10,40), btVector3(0,0,0), btVector3(8,8,8));
        enemyHitbox->owner = inimigo;
        enemyHitbox->type = "EnemyTrigger";
        enemyHitbox->dist = 15.0f;

		


        phyWorld.addPhysicsObject(enemyHitbox, COL_TRIGGER_ENEMY, COL_PLAYER);
        AddGameObject(enemyHitbox);
        
    }

	void Render() override {
	
		for (auto & gameObject : gameObjects) {
			gameObject->Render();
		}
        
sfb.Update(player->entity.position, direct.direction, camera.GroundForward()); // shadow area follows the player
		sfb.renderSceneOnBuffer();
		sfb.bindShadowMap();
        fbo->bindFrameBuffer(); //comentar pra rodar no mac

        
        MasterRenderer::GetInstance().render(sl, pointLights, direct, camera);
        
        fbo->unbindFrameBuffer(); //comentar pra rodar no mac
        fbo->resolveToFbo(*output); //comentar pra rodar no mac
        pp->doPostProcessing(output->colourTexture); //comentar pra rodar no mac
        
        guirenderer.render(GUITextures);
	};
};
