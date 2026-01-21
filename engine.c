#include "engine.h"
#include "entity.h"
#include "scene.h"
#include "stdio.h"
#include "resources.h"

// FUNCTIONS
void engineInit(IMXEngine* engine, SceneManager* sceneManager, ResourceManager* resourceManager) {
	engine->sceneManager = sceneManager;
    engine->framesCounter = 0;
    InitResourceManager(resourceManager);
	InitSceneManager(sceneManager);
    InitWindow(engine->screenWidth, engine->screenHeight, "IMXENGINE - FAPPY BIRD SO FAR");
    InitAudioDevice();
    SetTargetFPS(engine->fps);
};


void engineStart(IMXEngine* engine) {

    for (int i = 0; i < engine->sceneManager->sceneCount; i++) {
        Scene curScene = i;
        SceneData* curSceneData = engine->sceneManager->scenes[curScene];
        for (int j = 0; j < curSceneData->entityManager->entityCount; j++) {
            Entity curEntity = j;
            EntityData* curEntityData = curSceneData->entityManager->entities[curEntity];
            if (curEntityData == NULL) continue;
            if (curEntityData->start == NULL) continue;
            curEntityData->start(curEntityData);
        }
    }

    while (!WindowShouldClose())    // Detect window close button or ESC key
    {

        engine->framesCounter++;
        ClearBackground(RAYWHITE);
        BeginDrawing();

        // Update

        //FIX LATER: ONLY RENDER ON THE ACTIVE SCENE.
        for (int i = 0; i < engine->sceneManager->sceneCount; i++) {
            Scene curScene = i;
            SceneData* curSceneData = engine->sceneManager->scenes[curScene];
            for (int j = 0; j < curSceneData->entityManager->entityCount; j++) {
                
                Entity curEntity = j;
                EntityData* curEntityData = curSceneData->entityManager->entities[curEntity];

                if (curEntityData == NULL) continue;
                //RENDERING.. 

                // CHECK FOR RECT AS THE VISUAL THEN DRAW

                curEntityData->rectangleSprite.x = curEntityData->position.x;
                curEntityData->rectangleSprite.y = curEntityData->position.y;
                DrawRectanglePro(
                    (Rectangle)
                    {
                        curEntityData->position.x,
                        curEntityData->position.y,
                        curEntityData->rectangleSprite.width,
                        curEntityData->rectangleSprite.height
                    },
                    curEntityData->rectangleOrigin,
                    0,
                    curEntityData->rectangleColor);
                curEntityData->update(curEntityData);


                // DRAW ANIMATED SPRITES
                if (curEntityData->textureSprite != NULL && curEntityData->isHidden == false) {
                    curEntityData->textureSprite->framesCounter++;
                    //printf("THIS TEXTURE: %s HAS AN ANIMATED SPRITE. RENDER. \n", curEntityData->name);
                    if (curEntityData->textureSprite->framesCounter >= (engine->fps / curEntityData->textureSprite->frameSpeed))
                    {

                        // TODO: CHECK THE GROUP TABS IN CHROME
                        curEntityData->textureSprite->framesCounter = 0;
                        curEntityData->textureSprite->currentFrame++;

                        if (curEntityData->textureSprite->currentFrame > curEntityData->textureSprite->frames) 
                            curEntityData->textureSprite->currentFrame = 0;

                        curEntityData->textureSprite->frameSize.x = (float)curEntityData->textureSprite->currentFrame * (float) curEntityData->textureSprite->tex.width / curEntityData->textureSprite->frames;
                    }

                    //printf("drawing texture");
                    //DrawTexture(tex, 0, 0, WHITE);

                    //TODO: USE DRAWTEXRECPRO
                    //DrawTextureRec(*curEntityData->textureSprite->tex,
                    //    curEntityData->textureSprite->frameSize, 
                    //    curEntityData->position, WHITE);
                    
                    Rectangle texDest = curEntityData->textureSprite->frameSize;
                    texDest.x = curEntityData->position.x;
                    texDest.y = curEntityData->position.y;

                   

                    Rectangle frameSizeValidated = curEntityData->textureSprite->frameSize;
                    
                    if (curEntityData->flippedTexture.x) {
                        frameSizeValidated.width *= -1;

                    }
                    if (curEntityData->flippedTexture.y) {
                        frameSizeValidated.height *= -1;

                    }//checked if flipped or nah.. before rendering
                    
                    DrawTexturePro(
                        curEntityData->textureSprite->tex, 
                        frameSizeValidated,
                        texDest, 
                        curEntityData->rectangleOrigin, 
                        curEntityData->textureSprite->rotation,
                        WHITE);

                    //DEBUGGING 
                    //DrawRectangle(curEntityData->position.x, curEntityData->position.y, 2, 2, DARKGREEN);
                };

                // PHYSICS UPDATES
                if (curEntityData->rigid) {
                    // ADD GRAVITY MOTION TO RIGID ENTITIES
                    // GRAVITY
                    float deltaTime = GetFrameTime();
                    curEntityData->velocity.x = curEntityData->velocity.x + curEntityData->gravity.x * deltaTime;
                    curEntityData->velocity.y = curEntityData->velocity.y + curEntityData->gravity.y * deltaTime;
                    
                    Vector2 oldPosition = curEntityData->position;
                    
                    curEntityData->position.x = curEntityData->position.x + curEntityData->velocity.x * deltaTime;
                    curEntityData->position.y = curEntityData->position.y + curEntityData->velocity.y * deltaTime;

                    curEntityData->rectangleSprite.x = curEntityData->position.x;
                    curEntityData->rectangleSprite.y = curEntityData->position.y;

                    // COLLISION CHECKS FOR PHYSICS
                    curEntityData->collision.blockDown = false;
                    curEntityData->collision.blockUp = false;
                    curEntityData->collision.blockLeft = false;
                    curEntityData->collision.blockRight = false;

                    if (!curEntityData->canCollide) continue;
                    // COMPARE THIS TO   ALL ENTITIES IF IT COLLIDES
                    for (int k = 0; k < curSceneData->entityManager->entityCount; k++) {
                        EntityData* otherEntityData = curSceneData->entityManager->entities[k];
                        
                        if (otherEntityData == NULL || !otherEntityData->canCollide) continue;
                        
                        if (otherEntityData != curEntityData) {

                            Rectangle normalizedOther = (Rectangle){
                                    otherEntityData->rectangleSprite.x - otherEntityData->rectangleOrigin.x,
                                    otherEntityData->rectangleSprite.y - otherEntityData->rectangleOrigin.y,
                                    otherEntityData->rectangleSprite.width,
                                    otherEntityData->rectangleSprite.height
                            };

                            Rectangle normalizedCurrent = (Rectangle){
                                    curEntityData->rectangleSprite.x - curEntityData->rectangleOrigin.x,
                                    curEntityData->rectangleSprite.y - curEntityData->rectangleOrigin.y,
                                    curEntityData->rectangleSprite.width,
                                    curEntityData->rectangleSprite.height
                            };
                            
                            if (CheckCollisionRecs(normalizedOther, normalizedCurrent)){
                                curEntityData->collisionHit(curEntityData, otherEntityData);
                                
                                //Rectangle overlapRec = GetCollisionRec(otherEntityData->rectangleSprite, curEntityData->rectangleSprite);
                                Rectangle overlapRec = GetCollisionRec(normalizedOther, normalizedCurrent);
                                //DrawRectangleRec(overlapRec, DARKGREEN); DEBUGGING ONLY
                                Vector2 otherCenter =
                                    (Vector2){
                                        otherEntityData->rectangleSprite.x  + (otherEntityData->rectangleSprite.width / 2.0f),
                                        otherEntityData->rectangleSprite.y + (otherEntityData->rectangleSprite.height / 2.0f)
                                };

                                Vector2 curCenter =
                                    (Vector2){
                                        curEntityData->rectangleSprite.x + (curEntityData->rectangleSprite.width / 2.0f),
                                        curEntityData->rectangleSprite.y + (curEntityData->rectangleSprite.height / 2.0f)
                                };

                                if (overlapRec.width > overlapRec.height) {
                                    //this means it's horizontal. check centers of the shapes
                                    if (otherCenter.y > curCenter.y) {
                                        curEntityData->collision.blockDown = true;
                                    }
                                    else {
                                        curEntityData->collision.blockUp = true;
                                    }
                                }
                                else {
                                    if (otherCenter.x > curCenter.x) {
                                        curEntityData->collision.blockRight = true;
                                    }
                                    else {
                                        curEntityData->collision.blockLeft = true;
                                    }
                                }


                                if (!curEntityData->applyPhysicsToCollision) continue;

                                if (curEntityData->collision.blockDown) {
                                    //printf("blocked down");
                                    curEntityData->velocity.y = 0;
                                    curEntityData->position.y = oldPosition.y;
                                }

                                if (curEntityData->collision.blockLeft) {

                                    curEntityData->velocity.x = (curEntityData->velocity.x < 0)? 0 : curEntityData->velocity.x;
                                    curEntityData->position.x = oldPosition.x;
                                }

                                if (curEntityData->collision.blockRight) {
                                    curEntityData->velocity.x = (curEntityData->velocity.x > 0)? 0 : curEntityData->velocity.x;
                                    curEntityData->position.x = oldPosition.x;
                                }

                                if (curEntityData->collision.blockUp) {
                                    curEntityData->velocity.y = 1;
                                    curEntityData->position.y = oldPosition.y;
                                }
                            }
                        }
                    }
                }
                
                // 
            

            }
        }


       EndDrawing();
        // DEBUGGING BREAKPOINT FLAG

    }
    return;
};

