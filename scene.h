#pragma once
#include "string.h"
#include "entity.h"
#define MAX_SCENENAME 100

typedef int Scene;

typedef struct {
	char* sceneName;
	EntityManager* entityManager;
} SceneData;

typedef struct {
	SceneData* scenes[100];
	int sceneCount;
	Scene activeScene;
} SceneManager;

void InitSceneManager(SceneManager* manager);
Entity CreateScene(SceneManager* manager, char* name);
EntityData* GetSceneData(SceneManager* manager, Scene scene);
void LoadScene(Scene scene, void* loadData);
void UnloadScene(Scene scene);