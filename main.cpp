// THE LAST EXIT - MINI
// Your mouse is a flashlight. Find 5 hidden ghosts before time runs out!
// Click a ghost = jump scare. Click on nothing = lose 2 seconds.

#include "raylib.h"
#include <ctime>
#include <cmath>

const int   GHOSTS = 5;        // how many ghosts to find
const float SCALE  = 0.19f;    // ghost picture size (bigger = easier)

Texture2D ghost;
Sound scream;
int   gx[GHOSTS], gy[GHOSTS];  // where each ghost hides
bool  found[GHOSTS];           // has each ghost been caught?
int   foundCount, scare, flicker;
float timeLeft;

// The box around ghost number i (used for clicking)
Rectangle Box(int i)
{
    float w = ghost.width * SCALE, h = ghost.height * SCALE;
    return Rectangle{gx[i] - w / 2, gy[i] - h / 2, w, h};
}

// Hide the ghosts in new random places
void NewGame()
{
    for (int i = 0; i < GHOSTS; i++)
    {
        gx[i] = GetRandomValue(60, 740);
        gy[i] = GetRandomValue(120, 440);
        found[i] = false;
    }
    foundCount = 0;
    timeLeft = 40;
    scare = 0;
}

int main()
{
    InitWindow(800, 500, "The Last Exit - Mini");
    InitAudioDevice();
    SetTargetFPS(60);
    SetRandomSeed((unsigned int)time(NULL));
    HideCursor();

    ghost = LoadTexture("assets/ghost1.png");
    scream = LoadSound("assets/scream.wav");
    if (ghost.id == 0) { TraceLog(LOG_ERROR, "Run the game from INSIDE its folder!"); return 1; }
    NewGame();

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();
        bool playing = (foundCount < GHOSTS && timeLeft > 0);
        float nearest = 9999;                       // distance to the closest hidden ghost

        // ---------- UPDATE ----------
        if (playing)
        {
            timeLeft -= GetFrameTime();
            if (scare > 0) scare--;
            if (GetRandomValue(1, 200) == 1) flicker = 6;   // light flickers
            if (flicker > 0) flicker--;

            bool hit = false;
            for (int i = 0; i < GHOSTS; i++)
            {
                if (found[i]) continue;
                float d = sqrtf(powf(mouse.x - gx[i], 2) + powf(mouse.y - gy[i], 2));
                if (d < nearest) nearest = d;

                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && scare == 0 && CheckCollisionPointRec(mouse, Box(i)))
                {
                    found[i] = true;
                    foundCount++;
                    scare = 40;                      // JUMP SCARE!
                    PlaySound(scream);
                    hit = true;
                }
            }
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !hit && scare == 0) timeLeft -= 2;
        }
        else if (IsKeyPressed(KEY_ENTER)) NewGame();

        // ---------- DRAW ----------
        BeginDrawing();
        ClearBackground(Color{60, 40, 35, 255});                 // wall
        DrawRectangle(0, 330, 800, 170, Color{35, 22, 18, 255}); // floor
        DrawRectangle(320, 50, 130, 110, Color{20, 10, 30, 255});// window
        DrawCircle(370, 90, 20, MAROON);                         // red moon
        DrawCircle(600, 300, 5 + sinf((float)GetTime() * 12), ORANGE); // candle flame

        for (int i = 0; i < GHOSTS; i++)                         // hidden ghosts (almost invisible)
            if (!found[i])
                DrawTextureEx(ghost, Vector2{Box(i).x, Box(i).y}, 0, SCALE, Fade(WHITE, 0.15f));

        float dark = (flicker > 0) ? 0.99f : 0.92f;              // darkness with a hole at the mouse
        DrawRing(mouse, 100, 150, 0, 360, 40, Fade(BLACK, 0.5f));
        DrawRing(mouse, 150, 1500, 0, 360, 60, Fade(BLACK, dark));

        for (int i = 0; i < GHOSTS; i++)                         // caught ghosts glow
            if (found[i])
                DrawTextureEx(ghost, Vector2{Box(i).x, Box(i).y}, 0, SCALE, WHITE);

        if (nearest < 120)                                       // heartbeat: red pulsing border
        {
            float pulse = (sinf((float)GetTime() * 9) + 1) / 2;
            DrawRectangleLinesEx(Rectangle{0, 0, 800, 500}, 30, Fade(RED, 0.1f + 0.3f * pulse));
        }

        DrawText(TextFormat("Ghosts: %d/%d     Time: %d", foundCount, GHOSTS, (int)timeLeft), 20, 10, 25, WHITE);
        DrawCircle((int)mouse.x, (int)mouse.y, 3, WHITE);        // mouse dot

        if (scare > 0)                                           // jump scare picture
        {
            DrawRectangle(0, 0, 800, 500, Fade(BLACK, 0.8f));
            DrawTextureEx(ghost, Vector2{250.0f + GetRandomValue(-10, 10), 15.0f + GetRandomValue(-10, 10)}, 0, 0.9f, WHITE);
        }
        if (foundCount == GHOSTS)
        {
            DrawRectangle(0, 0, 800, 500, Fade(BLACK, 0.85f));
            DrawText("YOU ESCAPED!  Press ENTER", 150, 220, 40, GOLD);
        }
        else if (timeLeft <= 0)
        {
            DrawRectangle(0, 0, 800, 500, Fade(BLACK, 0.85f));
            DrawText("THEY GOT YOU...  Press ENTER", 120, 220, 40, RED);
        }
        EndDrawing();
    }

    UnloadTexture(ghost);
    UnloadSound(scream);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
