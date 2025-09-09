#include <raylib.h>
#include <stdlib.h>
#include <dirent.h>
#include <stdio.h>

//---- image utils ----
#define MAX_IMAGES 100

void DrawImage(Texture2D texture) {
    Rectangle sourceRect = { 0, 0, (float)texture.width, (float)texture.height };

    float destWidth  = (float)GetScreenWidth();
    float destHeight = (float)texture.height * (destWidth / (float)texture.width);
    float destY      = (GetScreenHeight() - destHeight) / 2;
    Rectangle destRect = { 0, destY, destWidth, destHeight };

    DrawTexturePro(texture, sourceRect, destRect, (Vector2){0, 0}, 0.0f, WHITE);
}


Texture2D* LoadImages(int *imageCount, char* file_path) {
    Texture2D* textures = (Texture2D*)malloc(sizeof(Texture2D) * MAX_IMAGES);
    if (!textures) {
        *imageCount = 0;
        return NULL;
    }

    DIR *dp = opendir(file_path);
    struct dirent *entry;
    *imageCount = 0;

    if (dp != NULL) {
        while ((entry = readdir(dp)) && *imageCount < MAX_IMAGES) {
            if (strstr(entry->d_name, ".png")) {
                char texturePath[512];
                snprintf(texturePath, sizeof(texturePath), "%s/%s", file_path, entry->d_name);
                
                textures[*imageCount] = LoadTexture(texturePath);
                if (textures[*imageCount].id > 0) {
                    (*imageCount)++;
                }
            }
        }
        closedir(dp);
    }

    return textures;
}

void UnloadTextures(Texture2D* textures, int imageCount) {
    if (!textures) return;

    for (int i = 0; i < imageCount; i++) {
        UnloadTexture(textures[i]);
    }
    free(textures);
}

void draw_image_background(Texture2D* textures, const int imageCount, int *currentImageIndex) {
    if (!textures) return;
    if (IsKeyPressed(KEY_T)) {
        *currentImageIndex = (*currentImageIndex + 1) % (imageCount + 1);
    }
    if (*currentImageIndex == imageCount) return;
    DrawImage(textures[*currentImageIndex]);
}
//---------------------

void UpdateStopwatch(float *timeElapsed, bool *running) {
    if (*running) {
        *timeElapsed += GetFrameTime();
    }

    if (IsKeyPressed(KEY_SPACE)) {
        *running = !*running;
    }

    if (IsKeyPressed(KEY_R)) {
        *timeElapsed = 0.0f;
        *running = false;
    }
}

void DrawStopwatch(float timeElapsed, bool running) {
    int hours = (int)(timeElapsed / 3600);
    int minutes = (int)(timeElapsed / 60) % 60;
    int seconds = (int)(timeElapsed) % 60;
    int milliseconds = (int)((timeElapsed - (int)timeElapsed) * 100);

    Color color = (Color){ 80, 80, 80, 230 }; // DARKGRAY
    if (timeElapsed != 0) {
        color = (running) ? (Color){ 0, 228, 48, 230 } : (Color){ 0, 121, 241, 230 }; // GREEN : BLUE
    }
    
    const char *timeText = TextFormat("%02d:%02d:%02d.%02d", hours, minutes, seconds, milliseconds);
    int fontSize = GetScreenWidth() * 0.188;
    DrawText(timeText, 5, (GetScreenHeight() - fontSize) / 2, fontSize, color);

    // Indicate focus
    if (IsWindowFocused()) {
        DrawLineEx((Vector2){0, GetScreenHeight()}, (Vector2){GetScreenWidth(), GetScreenHeight()}, 5, RED);
    }
}

void init_window(int screenWidth, int screenHeight) {
    InitWindow(screenWidth, screenHeight, "live split");
    SetWindowState(FLAG_WINDOW_UNDECORATED);
    SetWindowState(FLAG_WINDOW_TOPMOST);
    SetWindowPosition(GetMonitorWidth(GetCurrentMonitor()) - screenWidth, GetMonitorHeight(GetCurrentMonitor()) - screenHeight);
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    // set Icon
    // Image icon = LoadImage("./icons/icon.png");
    // SetWindowIcon(icon);
    // UnloadImage(icon);
}

int main(void) {
    const int screenWidth = 290;
    const int screenHeight = 64;
    init_window(screenWidth, screenHeight);

    float timeElapsed = 0.0f;
    bool running = false;
    
    int imageCount = 0;
    int currentImageIndex = -1;
    Texture2D* textures = LoadImages(&imageCount, "./backgrounds/");
    
    while (!WindowShouldClose()) {
        UpdateStopwatch(&timeElapsed, &running);

        BeginDrawing();
            ClearBackground(BLACK);
            draw_image_background(textures, imageCount, &currentImageIndex);
            DrawStopwatch(timeElapsed, running);
        EndDrawing();
    }

    UnloadTextures(textures, imageCount);
    CloseWindow();
    return 0;
}
