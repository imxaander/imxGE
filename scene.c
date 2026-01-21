#include <stdlib.h>

#include "scene.h"
#include "entity.h"
void InitSceneManager(SceneManager* manager) {
	//initialization of scene mangagers
	manager->sceneCount = 0;

};

Scene CreateScene(SceneManager* manager, char* name) {
	manager->scenes[manager->sceneCount] = (SceneData*)malloc(sizeof(SceneData));
	manager->scenes[manager->sceneCount]->entityManager = (EntityManager*) malloc(sizeof(EntityManager));
	manager->scenes[manager->sceneCount]->sceneName = name;
	InitEntityManager(manager->scenes[manager->sceneCount]->entityManager);
	return manager->sceneCount++;
};

EntityData* GetSceneData(SceneManager* manager, Scene scene) {
	return manager->scenes[scene];
};

void LoadScene(SceneManager* sceneManager, Scene scene, void* loadData) {
	//load scenes. this can contain shits that resets the screen etc.

	//loading scene should check if there's no scene loaded. if there is, it should error and say please unload the scene before
	//but we can also run unload for security. much better if we do that.
	ClearBackground(RAYWHITE);

	//free all memory <-- this is once we have every entit
	//for (int i = 0; i < sceneManager->sceneCount; i++) {
	//	
	//}
	
	//clear rendering
};

void UnloadScene(Scene scene) {

};