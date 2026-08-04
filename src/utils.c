#include "utils.h"
#include <math.h>

float getDistance(float x1, float y1, float x2, float y2){
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

//increment score by 1 every second
void updateScore(int *score){
    static float timer = 0.0f;
    timer += GetFrameTime();
    if(timer >= 1.0f){
        *score += 1;
        timer = 0.0f;
    }
}

void resetGame(Circle *player, Enemy *enemy, int *score, bool *gameOver, Bullet *bullets, Particle *particles){
    player->position.x = WIN_WIDTH/2;
    player->position.y = WIN_HEIGHT/2;

    enemy->circle.position.x = 10;
    enemy->circle.position.y = 20;

    *score = 0;
    *gameOver = false;
    for(int i = 0; i < MAX_BULLETS; i++){
        bullets[i].isActive = false;
    }
    for(int i = 0; i < 100; i++){
        particles[i].isActive = false;
    }
}

void beginGame(bool *gameStarted){
    *gameStarted = true;
}

Rectangle createButton(Vector2 position, Vector2 size, const char *text, Color color, Color textColor, int fontSize,
                      ButtonCallback callback, void *data){
    Rectangle button = {position.x, position.y, size.x, size.y};
    DrawRectangleRec(button, color);
    DrawText(text, position.x + (size.x - MeasureText(text, fontSize)) / 2, position.y + (size.y - fontSize) / 2, fontSize, textColor);

    bool hovered = false;

    if(CheckCollisionPointRec(GetMousePosition(), button)){
        hovered = true;
        color.r = (unsigned char)(color.r * 0.8f);
        color.g = (unsigned char)(color.g * 0.8f);
        color.b = (unsigned char)(color.b * 0.8f);
        DrawRectangleRec(button, color);
        DrawText(text, position.x + (size.x - MeasureText(text, fontSize)) / 2, position.y + (size.y - fontSize) / 2, fontSize, textColor);
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            callback(data);
        }
    }

    return button;
}