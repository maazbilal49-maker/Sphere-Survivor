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

void updatePlayer(Circle *player);
void updateEnemy(Enemy *enemy, Circle *player);
void playerShoot(Circle *player, Bullet *bullets);
void updateBullets(Bullet *bullets, Enemy *enemy, int *score);
void respawnEnemy(Enemy *enemy, Circle *player);
void drawBullets(Bullet *bullets);

#endif