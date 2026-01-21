#pragma once
#include "raylib.h"
#include "resources.h"
#define MAX_ENTITIES 1024
#define MAX_TEMPLATES 1024

typedef unsigned int Entity; // an id in the array of entities inside entitymanager
typedef unsigned int Tag;
typedef struct {
	bool blockLeft, blockRight, blockUp, blockDown;
} EntityCollisionInfo;

typedef struct {
	// METADATA
	char* name;
	int tag;

	// COLLISION
	bool hasCollider;
	Rectangle hitBox;

	// VISUALS 
	Rectangle rectangleSprite;
	Color rectangleColor;
	Vector2 rectangleOrigin;
	AnimatedSprite* textureSprite;
	Vector2 flippedTexture;
	bool isHidden;

	// PHYSICS
	Vector2 position;
	bool rigid;
	Vector2 velocity;
	Vector2 gravity;
	EntityCollisionInfo collision; // read only
	bool canCollide;
	bool applyPhysicsToCollision;

	// FUNCTIONS 
	void (*start)(EntityData);
	void (*update)(EntityData);

	void (*collisionHit)(EntityData, EntityData);
} EntityData;


typedef struct {
	EntityData* entities[1024];
	int entityCount;
} EntityManager;

typedef struct {
	EntityData* templates[MAX_TEMPLATES];
} TemplateManager;

void InitEntityManager(EntityManager* manager);
EntityData* CreateEntity(EntityManager* manager, char* name);
void SetEntityRec(EntityData* entityData, Rectangle rec, Color color);

//gets the entity copied template will allocate space for this entity then return its address
EntityData* CreateEntityFromTemplate(TemplateManager* templateManager, EntityManager* entityManager, int index);

//this copies entitydata and the pointer keys
void* CreateTemplate(TemplateManager* manager, EntityData* entity, int index);
EntityData* GetEntityData(EntityManager* manager, Entity entity);
void DestroyEntity(EntityManager* manager, EntityData* entityData);
