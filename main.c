#include "objects.h"
#include "raylib.h"
#include <stdio.h>

bool timer(float seconds) {
    static float t = 0.0f;
    t += GetFrameTime();
    if (t >= seconds) {
        t = 0.0f;
        return true;
    }
    return false;
}

void type_text(Font font, char line1[], char line2[], int screenHeight, float speed, int *counter, bool *finished) {
    int len1 = TextLength(line1);
    int len2 = TextLength(line2);

    if (*finished == false) {
        if (timer(speed)) {
            if (*counter < len1 || *counter < len2) {
                *counter = *counter + 1;
            } else {
                *finished = true;
            }
        }
    }

    char display_text[999] = {0};
    char display_text_2[999] = {0};
    for (int i = 0; i < *counter; i++) {
        if (i < len1)
            display_text[i] = line1[i];
        if (i < len2)
            display_text_2[i] = line2[i];
    }

    DrawTextEx(font, display_text, (Vector2){35.0f, screenHeight - 200.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text, (Vector2){30.0f, screenHeight - 205.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text, (Vector2){25.0f, screenHeight - 200.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text, (Vector2){30.0f, screenHeight - 195.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text, (Vector2){30.0f, screenHeight - 200.0f}, (float)screenHeight / 9.0f, 1.0f, BLACK);
    DrawTextEx(font, display_text_2, (Vector2){35.0f, screenHeight - 100.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text_2, (Vector2){30.0f, screenHeight - 105.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text_2, (Vector2){25.0f, screenHeight - 100.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text_2, (Vector2){30.0f, screenHeight - 95.0f}, (float)screenHeight / 9.0f, 1.0f, WHITE);
    DrawTextEx(font, display_text_2, (Vector2){30.0f, screenHeight - 100.0f}, (float)screenHeight / 9.0f, 1.0f, BLACK);
}

int main(void) {
    const int screenWidth = 1300;
    const int screenHeight = 700;
    float speed = 0.3f;
    int scene = 0;
    int counter = 0;
    int skip = 0;
    int currentFrame = 0;
    char title[11] = "chill cafe";
    int totalFrames = 38;
    float animSpeed = 0.06f;
    float textSpeed = 0.07f;
    bool textFinished = false;
    int liquid_w = 4;
    int x_grid = screenWidth / liquid_w;
    int y_grid = screenHeight / liquid_w;
    int pixels[x_grid * y_grid] = {};
    int shovel_touches[x_grid * y_grid] = {};

    InitWindow(screenWidth, screenHeight, "kewl lil cafe");
    Font silly = LoadFontEx("assets/augiepixel.ttf", 96, 0, 0);
    char hello[999] = "it was a gloomy night in the town";
    char hello_2[999] = "bills were piling up, it was scary.";
    char hello_3[999] = "rent was due & the shop might close";
    char hello_4[999] = "the date just kept coming closer....";
    char hello_5[999] = "dad and I were scared, our whole";
    char hello_6[999] = "house depends on this single bakery..";
    char hello_7[999] = "the responsibility had fallen on me";
    char hello_8[999] = "i only have a week, I need to win!!!";
    Texture2D story1 = LoadTexture("assets/story_1.png");
    Texture2D story2 = LoadTexture("assets/story_2.png");
    Texture2D story3 = LoadTexture("assets/story_3.png");
    Texture2D story4 = LoadTexture("assets/story_4.png");
    Texture2D animFrames[38];
    for (int i = 0; i < totalFrames; i++) {
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "assets/opening_anim/frame_%d.gif", i + 1);
        animFrames[i] = LoadTexture(buffer);
    }
    Texture2D button = LoadTexture("assets/start.png");
    int size_i = 0;
    int btnState = 0;
    bool btnAction = false;
    float baseWidth = (float)button.width * 0.7f;
    float baseHeight = (float)button.height * 0.7f;

    SimWorld sim = {0};
    init_objects(&sim, screenWidth, screenHeight, pixels, x_grid, y_grid, liquid_w, speed);
    add_image(&sim, "assets/shovel.png", 0.5f, 500.0f, 100.0f, -0.78f, true);
    add_image(&sim, "assets/spoon.png", 0.5f, 500.0f, 100.0f, -0.78f, true);

    Rectangle sourceRec = {0, 0, (float)button.width, (float)button.height};
    Vector2 mousePoint = {0.0f, 0.0f};
    Rectangle btnBounds = {screenWidth - 530.0f, screenHeight - 130.0f, (float)baseWidth, (float)baseHeight};
    int sy = 35;
    while (sy < 85) {
        int sx = 112;
        while (sx < 212) {
            pixels[sx + (sy * x_grid)] = 1;
            sx = sx + 1;
        }
        sy = sy + 1;
    }

    SetTargetFPS(120);

    while (!WindowShouldClose()) {
        mousePoint = GetMousePosition();

        if (scene == 0) {
            btnAction = false;
            if (CheckCollisionPointRec(mousePoint, btnBounds)) {
                if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                    btnState = 2;
                else
                    btnState = 1;
                if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    btnAction = true;
            } else
                btnState = 0;
            if (btnAction) {
                scene = 1;
            }
            if (btnState == 1 || btnState == 2) {
                if (size_i < 15) {
                    size_i = size_i + 2;
                }
            }
            if (btnState == 0) {
                if (size_i > 0) {
                    size_i = size_i - 2;
                }
            }
        }

        if (scene == 1) {
            if (timer(animSpeed)) {
                currentFrame++;
                if (currentFrame >= totalFrames) {
                    scene = 2;
                }
            }
        }

        if (scene == 6) {
            update_objects(&sim, speed);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (scene == 0) {
            DrawTexturePro(animFrames[0], (Rectangle){0, 0, (float)animFrames[0].width, (float)animFrames[0].height},
                           (Rectangle){0, 0, (float)screenWidth, (float)screenHeight}, (Vector2){0, 0}, 0.0f, WHITE);
            DrawTextEx(silly, title, (Vector2){55.0f, 50.0f}, (float)screenHeight / 5.0f, 1.0f, WHITE);
            DrawTextEx(silly, title, (Vector2){50.0f, 55.0f}, (float)screenHeight / 5.0f, 1.0f, WHITE);
            DrawTextEx(silly, title, (Vector2){45.0f, 50.0f}, (float)screenHeight / 5.0f, 1.0f, WHITE);
            DrawTextEx(silly, title, (Vector2){50.0f, 45.0f}, (float)screenHeight / 5.0f, 1.0f, WHITE);
            DrawTextEx(silly, title, (Vector2){50.0f, 50.0f}, (float)screenHeight / 5.0f, 1.0f, BLACK);

            Rectangle destRec = {btnBounds.x - ((float)size_i / 2.0f), btnBounds.y - ((float)size_i / 2.0f),
                                 (float)baseWidth + (float)size_i, (float)baseHeight + (float)size_i};
            DrawTexturePro(button, sourceRec, destRec, (Vector2){0, 0}, 0.0f, WHITE);
        }

        if (scene == 1) {
            DrawTexturePro(
                animFrames[currentFrame],
                (Rectangle){0, 0, (float)animFrames[currentFrame].width, (float)animFrames[currentFrame].height},
                (Rectangle){0, 0, (float)screenWidth, (float)screenHeight}, (Vector2){0, 0}, 0.0f, WHITE);

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                skip = skip + 1;
            }

            if (skip == 3) {
                counter = 0;
                textFinished = false;
                skip = 0;
                scene = 2;
            }
        }

        if (scene == 2) {
            DrawTexturePro(story1, (Rectangle){0, 0, (float)story1.width, (float)story1.height},
                           (Rectangle){0, 0, (float)screenWidth, (float)screenHeight}, (Vector2){0, 0}, 0.0f, WHITE);

            type_text(silly, hello, hello_2, screenHeight, textSpeed, &counter, &textFinished);

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                skip = skip + 1;
            }

            if (skip == 3) {
                counter = 0;
                textFinished = false;
                skip = 0;
                scene = 3;
            }

            if (textFinished == true) {
                if (timer(2.0f)) {
                    counter = 0;
                    textFinished = false;
                    skip = 0;
                    scene = 3;
                }
            }
        }

        if (scene == 3) {
            DrawTexturePro(story2, (Rectangle){0, 0, (float)story2.width, (float)story2.height},
                           (Rectangle){0, 0, (float)screenWidth, (float)screenHeight}, (Vector2){0, 0}, 0.0f, WHITE);
            type_text(silly, hello_3, hello_4, screenHeight, textSpeed, &counter, &textFinished);

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                skip = skip + 1;
            }

            if (skip == 3) {
                counter = 0;
                textFinished = false;
                skip = 0;
                scene = 4;
            }

            if (textFinished == true) {
                if (timer(2.0f)) {
                    counter = 0;
                    textFinished = false;
                    skip = 0;
                    scene = 4;
                }
            }
        }

        if (scene == 4) {
            DrawTexturePro(story3, (Rectangle){0, 0, (float)story3.width, (float)story3.height},
                           (Rectangle){0, 0, (float)screenWidth, (float)screenHeight}, (Vector2){0, 0}, 0.0f, WHITE);
            type_text(silly, hello_5, hello_6, screenHeight, textSpeed, &counter, &textFinished);

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                skip = skip + 1;
            }

            if (skip == 3) {
                counter = 0;
                textFinished = false;
                skip = 0;
                scene = 5;
            }

            if (textFinished == true) {
                if (timer(2.0f)) {
                    counter = 0;
                    textFinished = false;
                    skip = 0;
                    scene = 5;
                }
            }
        }

        if (scene == 5) {
            DrawTexturePro(story4, (Rectangle){0, 0, (float)story4.width, (float)story4.height},
                           (Rectangle){0, 0, (float)screenWidth, (float)screenHeight}, (Vector2){0, 0}, 0.0f, WHITE);
            type_text(silly, hello_7, hello_8, screenHeight, textSpeed, &counter, &textFinished);

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                skip = skip + 1;
            }

            if (skip == 3) {
                counter = 0;
                textFinished = false;
                skip = 0;
                scene = 6;
            }

            if (textFinished == true) {
                if (timer(2.0f)) {
                    counter = 0;
                    textFinished = false;
                    skip = 0;
                    scene = 6;
                }
            }
        }

        if (scene == 6) {
            ClearBackground(RAYWHITE);
            draw_objects(&sim, pixels, shovel_touches, x_grid, y_grid, liquid_w, speed);
        }
        EndDrawing();
    }

    unload_objects(&sim);
    UnloadFont(silly);
    for (int i = 0; i < totalFrames; i++) {
        UnloadTexture(animFrames[i]);
    }
    UnloadTexture(button);
    UnloadTexture(story1);
    UnloadTexture(story2);
    UnloadTexture(story3);
    UnloadTexture(story4);
    CloseWindow();
    return 0;
}
