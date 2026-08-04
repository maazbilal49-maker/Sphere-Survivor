#include "raylib.h"
#include "entities.h"
#include "utils.h"
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

#define MAX_BULLETS 100

void resetGameCallback(void *data){
    Circle *player = ((Circle **)data)[0];
    Enemy *enemy = ((Enemy **)data)[1];
    int *score = ((int **)data)[2];
    bool *gameOver = ((bool **)data)[3];
    Bullet *bullets = ((Bullet **)data)[4];
    Particle *particles = ((Particle **)data)[5];
    resetGame(player, enemy, score, gameOver, bullets, particles);
}

void beginGameCallback(void *data){
    bool *gameStarted = (bool *)data;
    beginGame(gameStarted);
}

int main(void){
    srand(time(NULL));
    InitWindow(WIN_WIDTH, WIN_HEIGHT, "Hello Raylib");

    InitAudioDevice();
    Sound gunshotSound = LoadSound("assets/gunshot.wav");
    SetTargetFPS(60);

    //make a circle
    Circle player = {
        .position = {WIN_WIDTH/2, WIN_HEIGHT/2},
        .radius = 50,
        .speed = 5.0f
    };

    Enemy enemy = {
        .circle = {
            .position = {10, 20},
            .radius = 50,
            .speed = 5.0f
        },
        .isActive = true
    };

    int score = 0;

    bool gameOver = false;
    Bullet bullets[MAX_BULLETS] = {0};
    Particle particles[100] = {0};
    initializeParticles(particles);

    void *resetData[] = {
            &player,
            &enemy,
            &score,
            &gameOver,
            &bullets,
            &particles
        };

        bool gameStarted = false; //boolean for main menu


    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_Q)){
            CloseWindow();
            return 0;
        }

        if(IsKeyPressed(KEY_R)){
            resetGame(&player, &enemy, &score, &gameOver, bullets, particles);
        }

        
        if(getDistance(player.position.x, player.position.y, enemy.circle.position.x, enemy.circle.position.y) < player.radius + enemy.circle.radius){
            enemy.isActive = false;
            gameOver = true;
        }

        if(!enemy.isActive && !gameOver){
            respawnEnemy(&enemy, &player);
        }

        BeginDrawing();
            if(gameStarted){
                updateBullets(bullets, &enemy, &score, particles);
                updateParticles(particles);
                if(!gameOver){
                    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                        playerShoot(&player, bullets);
                        PlaySound(gunshotSound);
                    }
                    updatePlayer(&player);
                    updateEnemy(&enemy, &player);
                    updateScore(&score);
                }
                ClearBackground(RAYWHITE);
                DrawCircleV(player.position, player.radius, MAROON);
                DrawCircleV(enemy.circle.position, enemy.circle.radius, DARKGREEN);
                DrawText(TextFormat("Score: %d", score), 10, 10, 20, BLACK);
            } else{
                ClearBackground(RAYWHITE);
                DrawText("Sphere Survivor", WIN_WIDTH/2 - MeasureText("Sphere Survivor", 40)/2, WIN_HEIGHT/2 - 20, 40, BLACK);
                createButton((Vector2){WIN_WIDTH/2 - 50, WIN_HEIGHT/2 + 40}, (Vector2){100, 40}, "Start", LIGHTGRAY, BLACK, 20, beginGameCallback, &gameStarted);
            }
            if(gameOver){
                for(int i = 0; i < MAX_BULLETS; i++){
                    bullets[i] = (Bullet){{0}};
                }
                for(int i = 0; i < 100; i++){
                    particles[i] = (Particle){{0}};
                }
                DrawText("Game Over!", WIN_WIDTH/2 - MeasureText("Game Over!", 40)/2, WIN_HEIGHT/2 - 20, 40, RED);
                Rectangle resetButton = createButton((Vector2){WIN_HEIGHT/2 + 40, WIN_WIDTH/2 - 50}, (Vector2){100, 40}, 
                "Restart", LIGHTGRAY, BLACK, 20, resetGameCallback, resetData);
            }
            drawBullets(bullets);
        EndDrawing();
    }
    
    UnloadSound(gunshotSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

