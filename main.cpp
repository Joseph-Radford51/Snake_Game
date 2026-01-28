#include <iostream>
#include <raylib.h>
#include <deque>

using namespace std;

Color green {173, 204, 96, 255};
Color darkgreen {43, 51, 24, 255};

int CellSize = 30;
int CellCount = 25;

class Snake 
{
    public : 
    deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    void Draw()
    {
        for (unsigned int i = 0; i < body.size(); i++)
        {
            int x = body[i].x;
            int y = body[i].y;
            Rectangle segment = Rectangle{x*CellSize, y*CellSize, CellSize, CellSize};
            DrawRectangleRounded(segment, 0.5, 6, darkgreen);
        }
    }

};

class Food{

    public: 
    Vector2 position;
    Texture2D texture;
    
        Food()
        {
            Image image = LoadImage("Graphics/food.png");
            texture =LoadTextureFromImage(image);
            UnloadImage(image);
            position = GenerateRandomPos();
        }

        ~Food()
        {
            UnloadTexture(texture);

        }

        void Draw()
        {
            DrawTexture(texture, position.x*CellSize, position.y*CellSize, WHITE);
        }
        
        Vector2 GenerateRandomPos()
        {
                float x = GetRandomValue (0, CellCount -1);
                float y = GetRandomValue (0, CellCount - 1);
                return Vector2{x, y};
        }

};



int main () {

    cout << "Testing" << endl;

    InitWindow(CellSize*CellCount, CellSize*CellCount, "Snake Game!");
    SetTargetFPS(60);

    
    Snake snake = Snake();
    Food food = Food();

    while(WindowShouldClose() == false)
    {
        BeginDrawing();

        //drawing
        ClearBackground(green);
        food.Draw();
        snake.Draw();

        EndDrawing();
    }

    
    CloseWindow();
    return 0;
}