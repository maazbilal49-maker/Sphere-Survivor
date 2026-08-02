#include "entities.h"
#include "utils.h"
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BULLETS 100
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

void playerShoot(Circle *player, Bullet *bullets){
    Vector2 mousePosition = GetMousePosition();
    Vector2 direction = {
        mousePosition.x - player->position.x,
        mousePosition.y - player->position.y
    };
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    if(length != 0){
        direction.x /= length;
        direction.y /= length;
    }

    const float bulletSpeed = 10.0f;
    for(int i = 0; i < MAX_BULLETS; i++){
        if(!bullets[i].isActive){
            bullets[i].rect = (Rectangle){
                player->position.x,
                player->position.y,
                5,
                5
            };

            bullets[i].velocity.x = direction.x * bulletSpeed;
            bullets[i].velocity.y = direction.y * bulletSpeed;
            bullets[i].isActive = true;
            break;
        }

    }
}

void updateBullets(Bullet *bullets, Enemy *enemy, int *score, Particle *particles){
    for(int i = 0; i < MAX_BULLETS; i++){
        

        if(bullets[i].isActive){
            bullets[i].rect.x += bullets[i].velocity.x;
            bullets[i].rect.y += bullets[i].velocity.y;
        }
        if(CheckCollisionRecs(bullets[i].rect, (Rectangle){enemy->circle.position.x, enemy->circle.position.y, enemy->circle.radius * 2, enemy->circle.radius * 2})){
            bullets[i].isActive = false;
            *score += 10;
            // Remove the bullet and enemy
            enemy->isActive = false;
            for(int j = 0; j < 100; j++){
                // Spawn particles at the enemy's position with random velocities and lifetimes
                Vector2 randomVelocity = {((float)(rand() % 200) - 100) / 100.0f, ((float)(rand() % 200) - 100) / 100.0f};
                float randomLifetime = (float)(rand() % 100) / 100.0f; // Random lifetime between 0 and 1 seconds
                spawnParticle(particles, enemy->circle.position, randomVelocity, randomLifetime, enemy, GREEN); //same color as enemy
            }
        }
        if(bullets[i].rect.x < 0 || bullets[i].rect.x > WIN_WIDTH || bullets[i].rect.y < 0 || bullets[i].rect.y > WIN_HEIGHT){
            bullets[i].isActive = false;
        }
    }
}

//Respawn the enemy based on the player's position
void respawnEnemy(Enemy *enemy, Circle *player){
    enemy->circle.position.x = (float)(rand() % WIN_WIDTH) + player->position.x;
    enemy->circle.position.y = (float)(rand() % WIN_HEIGHT) + player->position.y;
    enemy->isActive = true;
}

void drawBullets(Bullet *bullets){
    for(int i = 0; i < MAX_BULLETS; i++){
        if(bullets[i].isActive){
            DrawRectangleRec(bullets[i].rect, BLACK);
        }
    }
}

void updatePlayer(Circle *player){
    if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)){
        player->position.x += player->speed;
    }

    if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)){
        player->position.x -= player->speed;
    }

    if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)){
        player->position.y -= player->speed;
    }

    if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)){
        player->position.y += player->speed;
    }

    if(player->position.x - player->radius < 0){
        player->position.x = player->radius;
    }

    if(player->position.y - player->radius < 0){
        player->position.y = player->radius;
    }

    if(player->position.x + player->radius > WIN_WIDTH){
        player->position.x = WIN_WIDTH - player->radius;
    }

    if(player->position.y + player->radius > WIN_HEIGHT){
        player->position.y = WIN_HEIGHT - player->radius;
    }
}

void updateEnemy(Enemy *enemy, Circle *player){
    float distance = getDistance(enemy->circle.position.x, enemy->circle.position.y, player->position.x, player->position.y);

    if(distance > 0){
        float directionX = (player->position.x - enemy->circle.position.x) / distance;
        float directionY = (player->position.y - enemy->circle.position.y) / distance;

        enemy->circle.position.x += directionX * enemy->circle.speed;
        enemy->circle.position.y += directionY * enemy->circle.speed;
    }
}

void initializeParticles(Particle *particles){
    for(int i = 0; i < 100; i++){
        particles[i].isActive = false;
    }
}

void spawnParticle(Particle *particles, Vector2 position, Vector2 velocity, float lifetime, Enemy *enemy, Color color){
    for(int i = 0; i < 100; i++){
        if(particles[i].lifetime <= 0.0f){
            particles[i].position = position;
            particles[i].velocity = velocity;
            particles[i].lifetime = lifetime;
            particles[i].color = color;
            particles[i].isActive = true;
            break;
        }
    }
}

void updateParticles(Particle *particles){
    for(int i = 0; i < 100; i++){
        if(particles[i].isActive){
            particles[i].position.x += particles[i].velocity.x;
            particles[i].position.y += particles[i].velocity.y;
            particles[i].lifetime -= GetFrameTime();
            DrawCircleV(particles[i].position, 2, particles[i].color);
            if(particles[i].lifetime <= 0.0f){
                particles[i].isActive = false;
            }
        }
    }
}