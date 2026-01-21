#include "resources.h"
#include "stdlib.h"

void InitResourceManager(ResourceManager* manager) {
	//initializations.... 

};
void LoadAnimatedSprite(ResourceManager* manager, char* path, int frameSpeed, int frames, int index) {
	AnimatedSprite* createdAnimSprite = (AnimatedSprite*) malloc(sizeof(AnimatedSprite));

	createdAnimSprite->frames = frames;
	createdAnimSprite->frameSpeed = frameSpeed;
	createdAnimSprite->currentFrame = 0;
	createdAnimSprite->framesCounter = 0;
	createdAnimSprite->rotation = 0;
	// PLEASE LET MY ENGINE DO THIS! u suck xander..
	//createdAnimSprite->flipped = (Vector2){ 0, 0};
	//TODO: if there's better solution, write it 
	Texture2D createdAnimTex = LoadTexture(path);
	createdAnimSprite->tex = createdAnimTex;
	Rectangle frameSize = (Rectangle){ 0, 0, (float)createdAnimSprite->tex.width / frames, createdAnimSprite->tex.height};
	createdAnimSprite->frameSize = frameSize;
	manager->animatedSprites[index] = createdAnimSprite;

	return;
};

AnimatedSprite* GetAnimatedSprite(ResourceManager* manager, int index) {
	return manager->animatedSprites[index];
}


