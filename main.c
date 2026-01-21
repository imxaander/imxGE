//INCLUDE IMX ENGINE BY INCLUDING ENGINE.H
#include "engine.h"

// ESSENTIALS! REQUIRED
SceneManager sceneManager;
ResourceManager resourceManager;
TemplateManager templateManager;

// TAGS - USE THESE! OPTIONAL
enum Tags {

};

// ANIMATED SPRITES - USE THESE! OPTIONAL
enum AnimSprites {

};

// TEMPLATES - USE THESE! OPTIONAL
enum Templates {

};

// ENGINE CONFIG SEE IMXEngine Struct for info
IMXEngine engine = {
	288,
	512,
	60
};

// GLOBAL VARIABLES YOU CAN DECLARE HERE

//SOUNDS YOU CAN DECLARE HERE

// FUNCTIONS FOR ENTITIES LIKE UPDATE, COLLISION HIT AND START  YOU CAN DECLARE HERE!

// MAIN PROGRAM - ENTRY POINT FOR YOUR GAME HERE!
int main() {
	// FOR ENGINE INITIALIZATION
	engineInit(&engine, &sceneManager, &resourceManager);
	
	
	//MAKE SCENES HERE


	// SCENE 1 
	// ex. Scene firstScene = CreateScene(&sceneManager, "first Scene");

	//REFERENCE TO YOUR ENTITY MANAGER FOR FIRST SCENE
	// ex. EntityManager* firstSceneEnt = sceneManager.scenes[firstScene]->entityManager;

	//LOADING OF ANIMATED SPRITES HERE!
	// ex. LoadAnimatedSprite(&resourceManager, "resources/bluebird.png", 6, 3, BlueBird);
	
	// SOUND
	// ex. flapSound = LoadSound("resources/wing.wav");

	// ENTITY CREATION
	// ex. EntityData* background = CreateEntity(firstSceneEnt, "Background");
	// ex. setting texture sprites: background->textureSprite = GetAnimatedSprite(&resourceManager, Background);

	//  TEMPLATE CREATION EXAMPLE
	// EntityData* pipeTemplate = CreateEntity(firstSceneEnt, "PipeTemplate");
	// SetEntityRec(pipeTemplate, (Rectangle) { 0, 0, 52, 320 }, ColorAlpha(RED, 0));
	// pipeTemplate->tag = PipeTag;
	// pipeTemplate->rigid = true;
	// pipeTemplate->canCollide = true;
	// pipeTemplate->textureSprite = GetAnimatedSprite(&resourceManager, PipeGreen);
	// pipeTemplate->position = (Vector2){ engine.screenWidth + 10, 0 };
	// pipeTemplate->velocity = (Vector2){ -100, 0 };
	// pipeTemplate->gravity = (Vector2){ 0, 0 };
	// CreateTemplate(&templateManager, pipeTemplate, PipeTemplate);
	// (NOTE! NEED TO DESTROY TEMPLATES AFTER CREATING IT SO IT DOESNT DUPLICATE)
	// DestroyEntity(firstSceneEnt, pipeTemplate);

	// CREATION OF AN ENTITY FROM TEMPLATE
	// EntityData* base1 = CreateEntityFromTemplate(&templateManager, firstSceneEnt, BaseTemplate);
	// base1->position.y = engine.screenHeight - 86;
	// base1->position.x = 0;

	// SETTING AN UPDATE FUNCTION FOR AN ENTITY
	// EntityData* gameManager = CreateEntity(firstSceneEnt, "GameManager");
	// SetEntityRec(gameManager, (Rectangle) { 200, 150, 0, 0 }, ColorAlpha(RED, 1));
	// gameManager->update = &GameManagerUpdate;

	// GAME STATE FLAGS: OPTIONAL, THIS IS NOT REALLY REQUIRED FOR THE ENGINE
	// game.gameState = gameStarting;

	// START THE ENGINE!
	engineStart(&engine);
}
