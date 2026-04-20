#include "raylib.h"
#include <iostream>
#include <vector> 


class Bubble {
private: 
    Vector2 position;
    float radius;
    Color color;
    bool active;

public:
    Bubble() {
        radius = GetRandomValue(20, 60);
        position.x = GetRandomValue(radius, 800 - radius);
        position.y = GetRandomValue(radius, 450 - radius);
        color = { (unsigned char)GetRandomValue(50, 255), (unsigned char)GetRandomValue(50, 255), (unsigned char)GetRandomValue(50, 255), 255 };
        active = true;
    }

    void Draw() {
        if (active) DrawCircleV(position, radius, color);
    }

    bool CheckClick(Vector2 mousePos) {
        if (active && CheckCollisionPointCircle(mousePos, position, radius)) {
            active = false; 
            return true;
        }
        return false;
    }

    bool IsActive() { return active; }
};


int main() {
    
    InitWindow(800, 450, "Raylib OOP");
    SetTargetFPS(60);

    
    std::vector<Bubble> bubbles;
    int score = 0;
    int timer = 0;

    
    while (!WindowShouldClose()) {
        
        
        timer++;
        if (timer >= 60) { 
            bubbles.push_back(Bubble());
            timer = 0;
        }

        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();
            for (int i = bubbles.size() - 1; i >= 0; i--) {
                if (bubbles[i].CheckClick(mousePos)) {
                    score += 10;
                    break; 
                }
            }
        }

        
        for (auto it = bubbles.begin(); it != bubbles.end(); ) {
            if (!it->IsActive()) it = bubbles.erase(it);
            else ++it;
        }
        
        BeginDrawing();
        ClearBackground(RAYWHITE);

        
        for (auto& b : bubbles) {
            b.Draw();
        }
        DrawText(TextFormat("Score: %d", score), 10, 10, 20, DARKGRAY);

        
        EndDrawing();
    }

    
    CloseWindow();
    return 0;
}
