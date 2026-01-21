#include <stdlib.h>

#include "entity.h"
#include "memory.h"
//implementations go in here

void InitEntityManager(EntityManager* manager) {
	//init stuffs here.
	manager->entityCount = 0;
	return;
};

void emptyFunction(EntityData* entityData) { return; };

void emptyFunction2(EntityData* entityData1, EntityData* entityData2) { return; };
EntityData* CreateEntity(EntityManager* manager, char* name) {
	//default entityData 
	EntityData* createdEntity = (EntityData*) malloc(sizeof(EntityData));
	createdEntity->isHidden = false;
	createdEntity->tag = NULL;
	createdEntity->flippedTexture = (Vector2){ 0,0 };
	createdEntity->canCollide = false;
	createdEntity->name = name;
	createdEntity->rigid = false;
	createdEntity->velocity = (Vector2){ 0, 0 };
	createdEntity->gravity = (Vector2){ 0, 0 };
	createdEntity->start = &emptyFunction;
	createdEntity->update = &emptyFunction;
	createdEntity->collisionHit = &emptyFunction2;
	createdEntity->rectangleColor = ColorAlpha(GRAY, 0);
	createdEntity->rectangleSprite = (Rectangle){ 0, 0, 10, 10 };
	createdEntity->rectangleOrigin = (Vector2){0,0};
	createdEntity->textureSprite = (AnimatedSprite*) NULL;
	createdEntity->position = (Vector2){ 0,0 };
	createdEntity->applyPhysicsToCollision = false;
	manager->entities[manager->entityCount++] = createdEntity;
	return createdEntity;
};

void SetEntityRec(EntityData* entityData, Rectangle rec, Color color) {
	entityData->rectangleSprite = rec;
	entityData->position = (Vector2){rec.x, rec.y};
	entityData->rectangleColor = color;
	return;
};

EntityData* GetEntityData(EntityManager* manager, Entity entity) {
	return manager->entities[entity];
};

void DestroyEntity(EntityManager* manager, EntityData* entityData){
	for (int i = 0; i < manager->entityCount; i++) {
		if (manager->entities[i] == entityData) {
			free(manager->entities[i]);
			manager->entities[i] = NULL;
		}
	}
	return;
};


EntityData* CreateEntityFromTemplate(TemplateManager* templateManager, 
	EntityManager* entityManager, int index) {

	EntityData* createdEntityFromTemplate = (EntityData*)malloc(sizeof(EntityData));
	memcpy(createdEntityFromTemplate, templateManager->templates[index], sizeof(EntityData));



	entityManager->entities[entityManager->entityCount] = createdEntityFromTemplate;
	entityManager->entityCount++;
	return createdEntityFromTemplate;
};

//creates template for the entityData specified
void* CreateTemplate(TemplateManager* manager, EntityData* entity, int index) {

	EntityData* templateEntityData = (EntityData*)malloc(sizeof(EntityData));
	memcpy(templateEntityData, entity, sizeof(EntityData));

	manager->templates[index] = templateEntityData;
	return templateEntityData;
};