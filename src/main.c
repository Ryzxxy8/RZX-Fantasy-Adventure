#include "raylib.h"
#include <stdbool.h>

#define WORLD_WIDTH 1280
#define WORLD_HEIGHT 720
#define PLAYER_SPEED 260.0f

typedef struct Player {
    Vector2 position;
    float radius;
    int hp;
    int mana;
} Player;

typedef struct TouchControls {
    Rectangle up;
    Rectangle down;
    Rectangle left;
    Rectangle right;
    Rectangle attack;
    Rectangle magic;
    Rectangle special;
    Rectangle pause;
} TouchControls;

static bool PointInRect(Vector2 point, Rectangle rect) {
    return CheckCollisionPointRec(point, rect);
}

static bool TouchingRectangle(Rectangle rect) {
    int count = GetTouchPointCount();

    for (int i = 0; i < count; i++) {
        if (PointInRect(GetTouchPosition(i), rect)) return true;
    }

    // Mouse input also makes the on-screen controls testable on desktop.
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        return PointInRect(GetMousePosition(), rect);
    }

    return false;
}

static TouchControls MakeTouchControls(int screenWidth, int screenHeight) {
    const float unit = (float)screenHeight / 720.0f;
    const float button = 76.0f * unit;
    const float gap = 12.0f * unit;
    const float left = 34.0f * unit;
    const float bottom = (float)screenHeight - button - 28.0f * unit;
    const float right = (float)screenWidth - button - 34.0f * unit;

    TouchControls controls = {
        .up = { left + button + gap, bottom - button - gap, button, button },
        .down = { left + button + gap, bottom, button, button },
        .left = { left, bottom, button, button },
        .right = { left + 2.0f * (button + gap), bottom, button, button },
        .attack = { right - 2.0f * (button + gap), bottom, button, button },
        .magic = { right - (button + gap), bottom - button - gap, button, button },
        .special = { right, bottom, button, button },
        .pause = { (float)screenWidth - 58.0f * unit, 14.0f * unit, 44.0f * unit, 36.0f * unit }
    };

    return controls;
}

static void DrawControl(Rectangle rect, const char *label, bool active) {
    DrawRectangleRounded(rect, 0.25f, 8, active ? (Color){ 80, 170, 255, 210 } : (Color){ 30, 38, 58, 155 });
    DrawRectangleRoundedLines(rect, 0.25f, 8, (Color){ 220, 230, 255, 190 });
    int textWidth = MeasureText(label, 20);
    DrawText(label, (int)(rect.x + (rect.width - textWidth) / 2.0f),
             (int)(rect.y + (rect.height - 20.0f) / 2.0f), 20, RAYWHITE);
}

int main(void) {
#if defined(PLATFORM_ANDROID) || defined(PLATFORM_IOS)
    SetConfigFlags(FLAG_MSAA_4X_HINT);
#else
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
#endif

    InitWindow(WORLD_WIDTH, WORLD_HEIGHT, "RZX Fantasy Adventure");
    SetWindowMinSize(960, 540);
    SetTargetFPS(60);

    Player player = {
        .position = { WORLD_WIDTH / 2.0f, WORLD_HEIGHT / 2.0f },
        .radius = 22.0f,
        .hp = 100,
        .mana = 100
    };

    bool paused = false;
    const char *status = "Explore the world!";
    float statusTimer = 0.0f;

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();
        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();
        TouchControls controls = MakeTouchControls(screenWidth, screenHeight);

        bool up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP) || TouchingRectangle(controls.up);
        bool down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN) || TouchingRectangle(controls.down);
        bool left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT) || TouchingRectangle(controls.left);
        bool right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT) || TouchingRectangle(controls.right);

        if (IsKeyPressed(KEY_ESCAPE) || TouchingRectangle(controls.pause)) paused = !paused;

        if (!paused) {
            Vector2 direction = { (float)(right - left), (float)(down - up) };
            if (direction.x != 0.0f || direction.y != 0.0f) {
                direction = Vector2Normalize(direction);
                player.position.x += direction.x * PLAYER_SPEED * delta;
                player.position.y += direction.y * PLAYER_SPEED * delta;
            }

            player.position.x = Clamp(player.position.x, player.radius, (float)screenWidth - player.radius);
            player.position.y = Clamp(player.position.y, player.radius, (float)screenHeight - player.radius);

            if (IsKeyPressed(KEY_SPACE) || TouchingRectangle(controls.attack)) {
                status = "Sword attack!";
                statusTimer = 0.8f;
            }
            if (IsKeyPressed(KEY_J) || TouchingRectangle(controls.magic)) {
                if (player.mana >= 10) {
                    player.mana -= 10;
                    status = "Magic cast! -10 MP";
                } else {
                    status = "Not enough mana!";
                }
                statusTimer = 1.0f;
            }
            if (IsKeyPressed(KEY_K) || TouchingRectangle(controls.special)) {
                status = "Special ability!";
                statusTimer = 1.0f;
            }
        }

        if (statusTimer > 0.0f) statusTimer -= delta;

        BeginDrawing();
        ClearBackground((Color){ 17, 24, 39, 255 });

        DrawCircle((int)player.position.x, (int)player.position.y, player.radius, (Color){ 80, 170, 255, 255 });
        DrawCircleLines((int)player.position.x, (int)player.position.y, player.radius, RAYWHITE);
        DrawText("RZX FANTASY ADVENTURE", 24, 20, 24, RAYWHITE);
        DrawText(TextFormat("HP: %d", player.hp), 24, 58, 20, (Color){ 255, 110, 110, 255 });
        DrawText(TextFormat("MP: %d", player.mana), 24, 84, 20, (Color){ 100, 190, 255, 255 });
        DrawText("PC: WASD / Arrows | Space: Attack | J: Magic | K: Special | Esc: Pause",
                 24, screenHeight - 30, 16, LIGHTGRAY);

        // Touch controls are drawn for phones and remain mouse-testable on desktop.
        DrawControl(controls.up, "UP", up);
        DrawControl(controls.down, "DOWN", down);
        DrawControl(controls.left, "LEFT", left);
        DrawControl(controls.right, "RIGHT", right);
        DrawControl(controls.attack, "ATK", TouchingRectangle(controls.attack));
        DrawControl(controls.magic, "MAG", TouchingRectangle(controls.magic));
        DrawControl(controls.special, "SP", TouchingRectangle(controls.special));
        DrawControl(controls.pause, "II", paused);

        if (statusTimer > 0.0f) DrawText(status, screenWidth / 2 - MeasureText(status, 22) / 2, 70, 22, GOLD);
        if (paused) {
            DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 0, 0, 0, 150 });
            DrawText("PAUSED", screenWidth / 2 - 70, screenHeight / 2 - 15, 30, RAYWHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
