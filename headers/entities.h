#include "raylib.h"
#ifndef ENTITIES_H
#define ENTITIES_H

typedef struct {
    Vector2 position;
    float radius;
    float speed;
} Circle;

typedef struct{
    Circle circle;
    bool isActive;
} Enemy;

typedef struct{
    Rectangle rect;
    Vector2 velocity;
    bool isActive;
} Bullet;

typedef struct{
    Vector2 position;
    Vector2 velocity;
    float lifetime; // Random lifetime between 0 and 1 seconds (initialize at spawn)
    Color color; 
    bool isActive;
} Particle;

void updatePlayer(Circle *player);
void updateEnemy(Enemy *enemy, Circle *player);
void playerShoot(Circle *player, Bullet *bullets);
void updateBullets(Bullet *bullets, Enemy *enemy, int *score, Particle *particles);
void respawnEnemy(Enemy *enemy, Circle *player);
void drawBullets(Bullet *bullets);

void initializeParticles(Particle *particles);
void spawnParticle(Particle *particles, Vector2 position, Vector2 velocity, float lifetime, Enemy *enemy, Color color);
void updateParticles(Particle *particles);

#endif