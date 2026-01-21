#pragma once
#include "scene.h"
#include "entity.h"
#include "raylib.h"
#include "resources.h"

typedef struct {
	int screenWidth;
	int screenHeight;
	int fps;
	int framesCounter;
	EntityManager* entityManager;
	SceneManager* sceneManager;
	ResourceManager* resourceManager;
} IMXEngine;

// FUNCTIONS
void engineInit(IMXEngine* engine, SceneManager* sceneManager, ResourceManager* resourceManager);
void engineStart(IMXEngine* engine);