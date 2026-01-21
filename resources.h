#pragma once
#include "raylib.h"
typedef struct {
	Texture2D tex;
	Rectangle frameSize;
	int frames; //how many frames it has
	int frameSpeed; // frames per second
	int currentFrame;
	int framesCounter;
	int rotation;

} AnimatedSprite;


typedef struct {
	AnimatedSprite* animatedSprites[100];
} ResourceManager;


// this will load an animated sprite into the resource manager

void InitResourceManager(ResourceManager* manager);
void LoadAnimatedSprite(ResourceManager* manager, char* path, int frameSpeed, int frames, int index);
AnimatedSprite* GetAnimatedSprite(ResourceManager* manager, int index);
