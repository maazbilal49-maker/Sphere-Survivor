#include "raylib.h"
#include "entities.h"

#ifndef UTILS_H
#define UTILS_H

#define MAX_BULLETS 100
#define WIN_WIDTH 800
#define WIN_HEIGHT 600

typedef void (*ButtonCallback)(void *);

float getDistance(float x1, float y1, float x2, float y2);
void updateScore(int *score);
void resetGame(Circle *player, Enemy *enemy, int *score, bool *gameOver, Bullet *bullets, Particle *particles);
Rectangle createButton(Vector2 position, Vector2 size, const char *text, Color color, Color textColor, int fontSize,
                      ButtonCallback callback, void *data);

void beginGame(bool *gameStarted);

#endif