#include <stdlib.h>
#include "raylib.h"
#include "raymath.h"

int main() {

    const int width = 1800;
    const int height = 1000;
    InitWindow(width, height, "Simulação PI");
    SetTargetFPS(120);

    double cont = 0;
    Vector2 force;

    struct object{
        Vector2 position;
        double speed;
        double mass;
        int side;
        double oldSpeed;
    };

    object A = {{300, 750}, 0, 1, 100};
    object B = {{500, 750}, -1, 10000, 100};
    
    A.side = 75;
    B.side = pow(B.mass, 1/4) * 100;
    A.position.y = 750 - A.side;
    B.position.y = 750 - B.side;

    while (!WindowShouldClose()){


        if(A.position.x <= 0){
            cont ++;
            A.speed = A.speed * -1;
        }
        if((A.position.x + A.side) >=  B.position.x){
            cont++;
            A.oldSpeed = A.speed;
            B.oldSpeed = B.speed;

            A.speed = ((A.mass - B.mass) * A.oldSpeed + 2 * B.mass * B.oldSpeed) / (A.mass + B.mass);
            B.speed = ((B.mass - A.mass) * B.oldSpeed + 2 * A.mass * A.oldSpeed) / (B.mass + A.mass);
        }

        if(A.position.x <= 0){
            if((A.position.x + A.side) >=  B.position.x){
            if(A.speed < 0){
                A.position.x = B.side;
            }
        }}

        A.position.x += A.speed;
        B.position.x += B.speed;

        BeginDrawing();
        ClearBackground(GRAY);
        DrawRectangle(A.position.x, A.position.y, A.side, A.side, BLUE);
        DrawRectangle(B.position.x, B.position.y, B.side, B.side, RED);
        DrawText(TextFormat("Number of impacts: %g", cont), 30, 20, 50, RED);
        DrawText(TextFormat("A mass: %g", A.mass), 30, 65, 50, RED);
        DrawText(TextFormat("B mass: %g", B.mass), 30, 110, 50, RED);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}