#include "objects.h"
#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

Font silly;

bool timer(float seconds) {
    static float t = 0.0f;
    t += GetFrameTime();
    float time_left = seconds - t;
    if (t >= seconds) {
        t = 0.0f;
        return true;
    }
    DrawTextEx(silly, TextFormat("%.1f", time_left), (Vector2){25.0f, 20.0f}, 60.0f, 1.0f, WHITE);
    DrawTextEx(silly, TextFormat("%.1f", time_left), (Vector2){20.0f, 15.0f}, 60.0f, 1.0f, WHITE);
    DrawTextEx(silly, TextFormat("%.1f", time_left), (Vector2){15.0f, 20.0f}, 60.0f, 1.0f, WHITE);
    DrawTextEx(silly, TextFormat("%.1f", time_left), (Vector2){20.0f, 25.0f}, 60.0f, 1.0f, WHITE);
    DrawTextEx(silly, TextFormat("%.1f", time_left), (Vector2){20.0f, 20.0f}, 60.0f, 1.0f, BLACK);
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

int random_r(int min, int max) { return (rand() % (max - min + 1)) + min; }

int main(void) {
    srand(time(NULL));
    const int screenWidth = 1300;
    const int screenHeight = 700;
    float speed = 0.3f;
    int scene = 0;
    int counter = 0;
    int skip = 0;
    int i = 0;
    int counter2 = 0;
    int counter3 = 0;
    int counter4 = 0;
    int total_liquid = 0;
    int clicked_counter = 0;
    int random = 0;
    int random_x[99] = {0};
    int random_y[99] = {0};
    bool flag_mixed = false;
    bool flag_lost_7 = false;
    bool flag_won_7 = false;
    bool spawned = false;
    int flag_task = random_r(0, 1);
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
    int num_pixels = x_grid * y_grid;
    int shovel_touches[x_grid * y_grid] = {};

    InitWindow(screenWidth, screenHeight, "kewl lil cafe");
    InitAudioDevice();
    Music storytheme = LoadMusicStream("assets/story_theme.wav");
    SetMusicVolume(storytheme, 2.0f);
    Music starttheme = LoadMusicStream("assets/start_theme.wav");
    Music minigametheme = LoadMusicStream("assets/minigame_theme.wav");
    silly = LoadFontEx("assets/augiepixel.ttf", 96, 0, 0);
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
    Image img1 = LoadImage("assets/cement.png");
    ImageResize(&img1, 150, 150);
    Texture2D cement = LoadTextureFromImage(img1);
    UnloadImage(img1);
    Image img2 = LoadImage("assets/chalk.png");
    ImageResize(&img2, 150, 150);
    Texture2D chalk = LoadTextureFromImage(img2);
    UnloadImage(img2);
    Image img3 = LoadImage("assets/flour.png");
    ImageResize(&img3, 150, 150);
    Texture2D flour = LoadTextureFromImage(img3);
    UnloadImage(img3);
    Image img4 = LoadImage("assets/rocks.png");
    ImageResize(&img4, 150, 150);
    Texture2D rocks = LoadTextureFromImage(img4);
    UnloadImage(img4);
    Image img5 = LoadImage("assets/sand.png");
    ImageResize(&img5, 150, 150);
    Texture2D sand = LoadTextureFromImage(img5);
    UnloadImage(img5);
    int size_i = 0;
    int btnState = 0;
    bool btnAction = false;
    float baseWidth = (float)button.width * 0.7f;
    float baseHeight = (float)button.height * 0.7f;

    SimWorld sim = {0};
    init_objects(&sim, screenWidth, screenHeight, pixels, x_grid, y_grid, liquid_w, speed);

    Rectangle sourceRec = {0, 0, (float)button.width, (float)button.height};
    Vector2 mousePoint = {0.0f, 0.0f};
    Rectangle btnBounds = {screenWidth - 530.0f, screenHeight - 130.0f, (float)baseWidth, (float)baseHeight};
    int sy = 35;
    while (sy < 85) {
        int sx = 112;
        while (sx < 212) {
            random = random_r(1, 15);
            if (random == 5) {
                pixels[sx + (sy * x_grid)] = 4;
            } else {
                pixels[sx + (sy * x_grid)] = 1;
            }
            sx = sx + 1;
        }
        sy = sy + 1;
    }
    random = 0;

    i = 0;
    while (i != 5) {
        random_x[i] = random_r(150, screenWidth - 150);
        random_y[i] = random_r(150, screenHeight - 150);

        bool overlap = false;
        int j = 0;
        while (j < i) {
            int dx = random_x[i] - random_x[j];
            int dy = random_y[i] - random_y[j];
            if (dx < 0)
                dx = -dx;
            if (dy < 0)
                dy = -dy;

            if (dx < 150 && dy < 150) {
                overlap = true;
            }
            j = j + 1;
        }

        if (overlap == false) {
            i = i + 1;
        }
    }

    Rectangle bounds1 = {random_x[0], random_y[0], 150, 150};
    Rectangle bounds2 = {random_x[1], random_y[1], 150, 150};
    Rectangle bounds3 = {random_x[2], random_y[2], 150, 150};
    Rectangle bounds4 = {random_x[3], random_y[3], 150, 150};
    Rectangle bounds5 = {random_x[4], random_y[4], 150, 150};

    SetTargetFPS(120);

    while (!WindowShouldClose()) {
        mousePoint = GetMousePosition();

        UpdateMusicStream(storytheme);
        UpdateMusicStream(starttheme);
        UpdateMusicStream(minigametheme);

        if (scene == 0) {
            if (!IsMusicStreamPlaying(starttheme)) {
                PlayMusicStream(starttheme);
            }
            if (IsMusicStreamPlaying(storytheme)) {
                StopMusicStream(storytheme);
            }
            if (IsMusicStreamPlaying(minigametheme)) {
                StopMusicStream(minigametheme);
            }
        } else if (scene >= 1 && scene <= 5) {
            if (!IsMusicStreamPlaying(storytheme)) {
                PlayMusicStream(storytheme);
            }
            if (IsMusicStreamPlaying(starttheme)) {
                StopMusicStream(starttheme);
            }
            if (IsMusicStreamPlaying(minigametheme)) {
                StopMusicStream(minigametheme);
            }
        } else if (scene >= 6) {
            if (IsMusicStreamPlaying(starttheme)) {
                StopMusicStream(starttheme);
            }
            if (IsMusicStreamPlaying(storytheme)) {
                StopMusicStream(storytheme);
            }
            if (!IsMusicStreamPlaying(minigametheme)) {
                PlayMusicStream(minigametheme);
            }
        }

        bool isHovered1 = CheckCollisionPointRec(mousePoint, bounds1);
        bool isHovered2 = CheckCollisionPointRec(mousePoint, bounds2);
        bool isHovered3 = CheckCollisionPointRec(mousePoint, bounds3);
        bool isHovered4 = CheckCollisionPointRec(mousePoint, bounds4);
        bool isHovered5 = CheckCollisionPointRec(mousePoint, bounds5);

        if (scene == 7 && !flag_won_7 && !flag_lost_7) {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (isHovered3) {
                    flag_won_7 = true;
                } else if (isHovered1 || isHovered2 || isHovered4 || isHovered5) {
                    clicked_counter = clicked_counter + 1;
                    if (clicked_counter == 5) {
                        flag_lost_7 = true;
                    }
                }
            }
        }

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
            if (!spawned) {
                if (random_r(0, 1) == 0) {
                    random_x[6] = random_r(150, 340);
                } else {
                    random_x[6] = random_r(940, screenWidth - 150);
                }
                random_y[6] = random_r(150, 350);
                add_image(&sim, "assets/spoon.png", 0.5f, random_x[6], random_y[6], -0.78f, true);
                spawned = true;
            }
            update_objects(&sim, speed);
        }

        counter2 = 0;
        counter3 = 0;
        total_liquid = 0;

        while (counter2 != num_pixels) {
            if (pixels[counter2] == 4 || pixels[counter2] == 5) {
                counter3 = counter3 + 1;
            }
            if (pixels[counter2] == 4 || pixels[counter2] == 5 || pixels[counter2] == 2 || pixels[counter2] == 1) {
                total_liquid = total_liquid + 1;
            }
            counter2 = counter2 + 1;
        }

        if (counter3 > total_liquid / 1.7) {
            flag_mixed = true;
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
                if (timer(5.0f)) {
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
                if (flag_task == 0) {
                    scene = 6;
                } else if (flag_task == 1) {
                    scene = 7;
                }
            }

            if (textFinished == true) {
                if (timer(2.0f)) {
                    counter = 0;
                    textFinished = false;
                    skip = 0;
                    if (flag_task == 0) {
                        scene = 6;
                    } else if (flag_task == 1) {
                        scene = 7;
                    }
                }
            }
        }

        if (scene == 6) {
            ClearBackground(GRAY);
            if (timer(7.0)) {
                if (flag_mixed == false) {
                    exit(0);
                }
            }
            draw_objects(&sim, pixels, shovel_touches, x_grid, y_grid, liquid_w, speed);
            if (flag_mixed == true) {
                DrawText("Congrats! You Mixed It UP!!", 190, 200, 20, LIGHTGRAY);
                if (timer(1.5f)) {
                    b2DestroyBody(sim.items[0].body);
                    UnloadImage(sim.items[0].img);
                    UnloadTexture(sim.items[0].tex);
                    sim.item_count = 0;
                    spawned = false;
                    flag_won_7 = false;
                    flag_lost_7 = false;
                    clicked_counter = 0;
                    i = 0;
                    while (i != 5) {
                        random_x[i] = random_r(150, screenWidth - 150);
                        random_y[i] = random_r(150, screenHeight - 150);
                        bool overlap = false;
                        int j = 0;
                        while (j < i) {
                            int dx = random_x[i] - random_x[j];
                            int dy = random_y[i] - random_y[j];
                            if (dx < 0)
                                dx = -dx;
                            if (dy < 0)
                                dy = -dy;
                            if (dx < 150 && dy < 150)
                                overlap = true;
                            j = j + 1;
                        }
                        if (overlap == false)
                            i = i + 1;
                    }
                    bounds1 = (Rectangle){random_x[0], random_y[0], 150, 150};
                    bounds2 = (Rectangle){random_x[1], random_y[1], 150, 150};
                    bounds3 = (Rectangle){random_x[2], random_y[2], 150, 150};
                    bounds4 = (Rectangle){random_x[3], random_y[3], 150, 150};
                    bounds5 = (Rectangle){random_x[4], random_y[4], 150, 150};
                    scene = 7;
                }
            }
        }

        if (scene == 7) {
            ClearBackground(GRAY);
            DrawTexture(cement, random_x[0], random_y[0], WHITE);
            DrawTexture(chalk, random_x[1], random_y[1], WHITE);
            DrawTexture(flour, random_x[2], random_y[2], WHITE);
            DrawTexture(rocks, random_x[3], random_y[3], WHITE);
            DrawTexture(sand, random_x[4], random_y[4], WHITE);
            if (flag_lost_7 == true && flag_won_7 == false) {
                DrawText("Congrats! You FUCKING LOST!!", 190, 200, 20, RED);
            }
            if (flag_won_7 == true && flag_lost_7 == false) {
                DrawText("Congrats! You FUCKING WON!!", 190, 200, 20, RED);
            }
            if (timer(1.8f)) {
                if (flag_won_7 == false) {
                    exit(0);
                }
                if (flag_won_7 == true) {
                    flag_mixed = false;
                    counter2 = 0;
                    counter3 = 0;
                    counter4 = 0;
                    total_liquid = 0;
                    while (counter4 != num_pixels) {
                        if (pixels[counter4] == 4 || pixels[counter4] == 1) {
                            random = random_r(1, 15);
                            if (random == 5) {
                                pixels[counter4] = 4;
                            } else {
                                pixels[counter4] = 1;
                            }
                        } else if (pixels[counter4] == 5 || pixels[counter4] == 2) {
                            random = random_r(1, 15);
                            if (random == 5) {
                                pixels[counter4] = 5;
                            } else {
                                pixels[counter4] = 2;
                            }
                        }
                        shovel_touches[counter4] = 0;
                        counter4 = counter4 + 1;
                    }
                    random = 0;
                    scene = 6;
                }
            }
        }

        EndDrawing();
    }

    unload_objects(&sim);
    UnloadFont(silly);
    for (int i = 0; i < totalFrames; i++) {
        UnloadTexture(animFrames[i]);
    }
    UnloadMusicStream(storytheme);
    UnloadMusicStream(starttheme);
    UnloadMusicStream(minigametheme);
    CloseAudioDevice();
    UnloadTexture(button);
    UnloadTexture(story1);
    UnloadTexture(story2);
    UnloadTexture(story3);
    UnloadTexture(story4);
    UnloadTexture(cement);
    UnloadTexture(chalk);
    UnloadTexture(flour);
    UnloadTexture(rocks);
    UnloadTexture(sand);
    CloseWindow();
    return 0;
}
