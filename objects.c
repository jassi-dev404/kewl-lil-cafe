#include "objects.h"
#include "raylib.h"
#include <math.h>
#include <stdlib.h>

#define SHOVEL_TOUCHES 4

static b2BodyId make_body(b2WorldId worldId, float x, float y, float w, float h, float tilt, bool isDynamic) {
    float scale = 50.0f;
    b2BodyDef def = b2DefaultBodyDef();
    if (isDynamic) {
        def.type = b2_dynamicBody;
    }
    def.position = (b2Vec2){x / scale, y / scale};
    def.rotation = b2MakeRot(tilt);
    b2BodyId body = b2CreateBody(worldId, &def);
    b2Polygon box = b2MakeBox((w / 2.0f) / scale, (h / 2.0f) / scale);
    b2ShapeDef shape = b2DefaultShapeDef();
    b2CreatePolygonShape(body, &shape, &box);
    return body;
}

static void make_bowl(b2WorldId worldId, int *pixels, int x_grid, int y_grid, int liquid_w) {
    int parts[3][4] = {{420, 620, 460, 20}, {420, 380, 20, 240}, {860, 380, 20, 240}};
    int i = 0;
    while (i < 3) {
        int x = parts[i][0];
        int y = parts[i][1];
        int w = parts[i][2];
        int h = parts[i][3];
        make_body(worldId, x + w / 2.0f, y + h / 2.0f, (float)w, (float)h, 0.0f, false);
        int py = y / liquid_w;
        while (py < (y + h) / liquid_w && py < y_grid) {
            int px = x / liquid_w;
            while (px < (x + w) / liquid_w && px < x_grid) {
                pixels[py * x_grid + px] = 3;
                px++;
            }
            py++;
        }
        i++;
    }
}

static void draw_bowl(void) {
    DrawRectangle(420, 620, 460, 20, DARKBROWN);
    DrawRectangle(420, 380, 20, 240, DARKBROWN);
    DrawRectangle(860, 380, 20, 240, DARKBROWN);
}

static bool is_image(SimImage item, int px, int py, int liquid_w) {
    float scale = 50.0f;
    b2Vec2 pos = b2Body_GetPosition(item.body);
    float rad = b2Rot_GetAngle(b2Body_GetRotation(item.body));
    float dx = (px * liquid_w + liquid_w * 0.5f) - (pos.x * scale);
    float dy = (py * liquid_w + liquid_w * 0.5f) - (pos.y * scale);
    float lx = dx * cosf(-rad) - dy * sinf(-rad);
    float ly = dx * sinf(-rad) + dy * cosf(-rad);
    int tx = (int)(lx + item.img.width * 0.5f);
    int ty = (int)(ly + item.img.height * 0.5f);
    if (tx < 0 || tx >= item.img.width || ty < 0 || ty >= item.img.height) {
        return false;
    }
    return GetImageColor(item.img, tx, ty).a > 25;
}

static int hit_image(SimImage *items, int item_count, int px, int py, int liquid_w) {
    int i = 0;
    while (i < item_count) {
        if (is_image(items[i], px, py, liquid_w)) {
            return i;
        }
        i++;
    }
    return -1;
}

static void push_image(int *pixels, SimImage *items, int item_count, int hit_idx, int from_idx, int px, int py, int x_grid, int y_grid, int liquid_w, int put_moving, int put_settled) {
    SimImage item = items[hit_idx];
    b2Vec2 vel = b2Body_GetLinearVelocity(item.body);
    b2Vec2 spos = b2Body_GetPosition(item.body);
    float rad = b2Rot_GetAngle(b2Body_GetRotation(item.body));
    float dx = (px * liquid_w + liquid_w * 0.5f) - (spos.x * 50.0f);
    float dy = (py * liquid_w + liquid_w * 0.5f) - (spos.y * 50.0f);
    float lx = dx * cosf(-rad) - dy * sinf(-rad);

    int dirX = (vel.x > 0.15f) ? 1 : ((vel.x < -0.15f) ? -1 : ((lx < 0.0f) ? -1 : 1));
    int x_dirs[2] = {dirX, -dirX};

    int r = 1;
    while (r <= 40) {
        int dy_off = 0;
        while (dy_off <= r) {
            int ny = py - dy_off;
            if (ny >= 0 && ny < y_grid) {
                int xi = 0;
                while (xi < 2) {
                    int sx = px;
                    int step = 0;
                    while (step <= r) {
                        if (step > 0) {
                            sx += x_dirs[xi];
                        }
                        if (sx < 0 || sx >= x_grid) {
                            break;
                        }
                        int check_idx = ny * x_grid + sx;
                        if (pixels[check_idx] == 3) {
                            break;
                        }
                        if (step == r && pixels[check_idx] == 0 && hit_image(items, item_count, sx, ny, liquid_w) == -1) {
                            pixels[from_idx] = 0;
                            pixels[check_idx] = (check_idx > from_idx) ? put_moving : put_settled;
                            return;
                        }
                        step++;
                    }
                    xi++;
                }
            }
            dy_off++;
        }
        r++;
    }
}

void init_objects(SimWorld *sim, int screenWidth, int screenHeight, int *pixels, int x_grid, int y_grid, int liquid_w, float speed) {
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = (b2Vec2){0.0f, 50.0f * speed};
    sim->worldId = b2CreateWorld(&worldDef);
    sim->item_count = 0;

    make_body(sim->worldId, screenWidth / 2.0f, screenHeight + 25.0f, (float)screenWidth, 50.0f, 0.0f, false);
    make_body(sim->worldId, screenWidth / 2.0f, -25.0f, (float)screenWidth, 50.0f, 0.0f, false);
    make_body(sim->worldId, -25.0f, screenHeight / 2.0f, 50.0f, (float)screenHeight, 0.0f, false);
    make_body(sim->worldId, screenWidth + 25.0f, screenHeight / 2.0f, 50.0f, (float)screenHeight, 0.0f, false);
    make_bowl(sim->worldId, pixels, x_grid, y_grid, liquid_w);
}

void add_image(SimWorld *sim, const char *path, float imgScale, float x, float y, float tilt, bool isDynamic) {
    if (sim->item_count >= 32) {
        return;
    }
    SimImage item = {0};
    item.img = LoadImage(path);
    ImageCrop(&item.img, GetImageAlphaBorder(item.img, 0.1f));
    ImageResize(&item.img, (int)(item.img.width * imgScale), (int)(item.img.height * imgScale));
    item.tex = LoadTextureFromImage(item.img);
    item.body = make_body(sim->worldId, x, y, (float)item.tex.width, (float)item.tex.height, tilt, isDynamic);
    sim->items[sim->item_count] = item;
    sim->item_count = sim->item_count + 1;
}

void update_objects(SimWorld *sim, float speed) {
    float scale = 50.0f;
    Vector2 mousePoint = GetMousePosition();
    b2Vec2 mouseWorld = {mousePoint.x / scale, mousePoint.y / scale};

    b2World_SetGravity(sim->worldId, (b2Vec2){0.0f, 50.0f * speed});

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        int i = sim->item_count - 1;
        while (i >= 0) {
            b2Vec2 local = b2Body_GetLocalPoint(sim->items[i].body, mouseWorld);
            if (fabsf(local.x) <= (sim->items[i].tex.width / 2.0f + 10.0f) / scale &&
                fabsf(local.y) <= (sim->items[i].tex.height / 2.0f + 10.0f) / scale) {
                sim->items[i].pickedUp = true;
                sim->items[i].grabLocal = local;
                break;
            }
            i--;
        }
    }

    int i = 0;
    while (i < sim->item_count) {
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            sim->items[i].pickedUp = false;
        }
        if (sim->items[i].pickedUp) {
            b2Vec2 grabWorld = b2Body_GetWorldPoint(sim->items[i].body, sim->items[i].grabLocal);
            b2Vec2 vel = b2Body_GetLinearVelocity(sim->items[i].body);
            float mass = b2Body_GetMass(sim->items[i].body);
            float dx = fmaxf(-2.5f, fminf(2.5f, mouseWorld.x - grabWorld.x));
            float dy = fmaxf(-2.5f, fminf(2.5f, mouseWorld.y - grabWorld.y));
            b2Vec2 force = {(dx * 120.0f - vel.x * 22.0f) * mass, (dy * 120.0f - vel.y * 22.0f) * mass};
            b2Body_ApplyForce(sim->items[i].body, force, grabWorld, true);
            b2Body_SetAngularVelocity(sim->items[i].body, b2Body_GetAngularVelocity(sim->items[i].body) * 0.85f);
        }
        i++;
    }

    b2World_Step(sim->worldId, 1.0f / 60.0f, 4);
}

void draw_objects(SimWorld *sim, int *pixels, int *shovel_touches, int x_grid, int y_grid, int liquid_w, float speed) {
    draw_bowl();

    float scale = 50.0f;
    int i = 0;
    while (i < sim->item_count) {
        b2Vec2 pos = b2Body_GetPosition(sim->items[i].body);
        float angle = b2Rot_GetAngle(b2Body_GetRotation(sim->items[i].body)) * RAD2DEG;
        DrawTexturePro(sim->items[i].tex, (Rectangle){0.0f, 0.0f, (float)sim->items[i].tex.width, (float)sim->items[i].tex.height},
                       (Rectangle){pos.x * scale, pos.y * scale, (float)sim->items[i].tex.width, (float)sim->items[i].tex.height},
                       (Vector2){sim->items[i].tex.width / 2.0f, sim->items[i].tex.height / 2.0f}, angle, WHITE);
        i++;
    }

    int pixels_size = x_grid * y_grid;
    int steps = (speed > 0.0f) ? (int)fmaxf(1.0f, roundf(3.0f * speed)) : 0;
    int max_fall = (speed > 0.0f) ? (int)fmaxf(1.0f, roundf(3.0f * speed)) : 0;

    if (steps == 0) {
        int pixel_counter = 0;
        int pixel_y = 0;
        while (pixel_y != y_grid) {
            int pixel_x = 0;
            while (pixel_x != x_grid) {
                if (pixels[pixel_counter] == 1 || pixels[pixel_counter] == 2) {
                    DrawRectangle(pixel_x * liquid_w, pixel_y * liquid_w, liquid_w, liquid_w, (Color){255, 255, 255, 255});
                    pixels[pixel_counter] = 1;
                } else if (pixels[pixel_counter] == 4 || pixels[pixel_counter] == 5) {
                    DrawRectangle(pixel_x * liquid_w, pixel_y * liquid_w, liquid_w, liquid_w, (Color){247, 232, 181, 255});
                    pixels[pixel_counter] = 4;
                }
                pixel_counter = pixel_counter + 1;
                pixel_x = pixel_x + 1;
            }
            pixel_y = pixel_y + 1;
        }
        return;
    }

    int step = 0;
    while (step < steps) {
        int pixel_counter = 0;
        int pixel_y = 0;
        while (pixel_y != y_grid) {
            int pixel_x = 0;
            while (pixel_x != x_grid) {
                if (pixels[pixel_counter] == 1 || pixels[pixel_counter] == 4) {
                    int put_settled = 1;
                    int put_moving = 2;
                    Color sand_color = (Color){255, 255, 255, 255};
                    if (pixels[pixel_counter] == 4) {
                        put_settled = 4;
                        put_moving = 5;
                        sand_color = (Color){247, 232, 181, 255};
                    }

                    int hit = hit_image(sim->items, sim->item_count, pixel_x, pixel_y, liquid_w);

                    if (hit == 0) {
                        shovel_touches[pixel_counter] = shovel_touches[pixel_counter] + 1;
                        if (shovel_touches[pixel_counter] >= SHOVEL_TOUCHES) {
                            put_settled = 4;
                            put_moving = 5;
                            sand_color = (Color){247, 232, 181, 255};
                        }
                    }

                    if (step == steps - 1) {
                        DrawRectangle(pixel_x * liquid_w, pixel_y * liquid_w, liquid_w, liquid_w, sand_color);
                    }

                    if (hit != -1) {
                        int before = pixels[pixel_counter];
                        push_image(pixels, sim->items, sim->item_count, hit, pixel_counter, pixel_x, pixel_y, x_grid, y_grid, liquid_w, put_moving, put_settled);
                        if (hit == 0 && shovel_touches[pixel_counter] >= SHOVEL_TOUCHES && pixels[pixel_counter] == before) {
                            pixels[pixel_counter] = 4;
                        }
                    } else if (pixel_counter + x_grid < pixels_size) {
                        int fall = 0;
                        while (fall < max_fall && (pixel_y + fall + 1) < y_grid &&
                               pixels[pixel_counter + (fall + 1) * x_grid] == 0 &&
                               hit_image(sim->items, sim->item_count, pixel_x, pixel_y + fall + 1, liquid_w) == -1) {
                            fall = fall + 1;
                        }
                        if (fall > 0) {
                            pixels[pixel_counter] = 0;
                            pixels[pixel_counter + fall * x_grid] = put_moving;
                        } else {
                            bool right_open = (pixel_x < x_grid - 1) && pixels[pixel_counter + x_grid + 1] == 0 && hit_image(sim->items, sim->item_count, pixel_x + 1, pixel_y + 1, liquid_w) == -1;
                            bool left_open = (pixel_x > 0) && pixels[pixel_counter + x_grid - 1] == 0 && hit_image(sim->items, sim->item_count, pixel_x - 1, pixel_y + 1, liquid_w) == -1;
                            if (right_open && !left_open) {
                                pixels[pixel_counter] = 0;
                                pixels[pixel_counter + x_grid + 1] = put_moving;
                            } else if (!right_open && left_open) {
                                pixels[pixel_counter] = 0;
                                pixels[pixel_counter + x_grid - 1] = put_moving;
                            } else if (right_open && left_open) {
                                int random = rand() % 2;
                                if (random == 1) {
                                    pixels[pixel_counter] = 0;
                                    pixels[pixel_counter + x_grid + 1] = put_moving;
                                }
                                if (random == 0) {
                                    pixels[pixel_counter] = 0;
                                    pixels[pixel_counter + x_grid - 1] = put_moving;
                                }
                            } else {
                                bool side_right = (pixel_x < x_grid - 1) && pixels[pixel_counter + 1] == 0 && hit_image(sim->items, sim->item_count, pixel_x + 1, pixel_y, liquid_w) == -1;
                                bool side_left = (pixel_x > 0) && pixels[pixel_counter - 1] == 0 && hit_image(sim->items, sim->item_count, pixel_x - 1, pixel_y, liquid_w) == -1;
                                if (side_right && !side_left) {
                                    pixels[pixel_counter] = 0;
                                    pixels[pixel_counter + 1] = put_moving;
                                } else if (!side_right && side_left) {
                                    pixels[pixel_counter] = 0;
                                    pixels[pixel_counter - 1] = put_moving;
                                } else if (side_right && side_left) {
                                    int random = rand() % 2;
                                    if (random == 1) {
                                        pixels[pixel_counter] = 0;
                                        pixels[pixel_counter + 1] = put_moving;
                                    }
                                    if (random == 0) {
                                        pixels[pixel_counter] = 0;
                                        pixels[pixel_counter - 1] = put_moving;
                                    }
                                }
                            }
                        }
                    }
                } else if (pixels[pixel_counter] == 2 || pixels[pixel_counter] == 5) {
                    if (step == steps - 1) {
                        Color sand_color = (Color){255, 255, 255, 255};
                        if (pixels[pixel_counter] == 5) {
                            sand_color = (Color){247, 232, 181, 255};
                        }
                        DrawRectangle(pixel_x * liquid_w, pixel_y * liquid_w, liquid_w, liquid_w, sand_color);
                    }
                    if (pixels[pixel_counter] == 5) {
                        pixels[pixel_counter] = 4;
                    } else {
                        pixels[pixel_counter] = 1;
                    }
                }
                pixel_counter = pixel_counter + 1;
                pixel_x = pixel_x + 1;
            }
            pixel_y = pixel_y + 1;
        }
        step = step + 1;
    }
}

void unload_objects(SimWorld *sim) {
    int i = 0;
    while (i < sim->item_count) {
        UnloadImage(sim->items[i].img);
        UnloadTexture(sim->items[i].tex);
        i++;
    }
    b2DestroyWorld(sim->worldId);
}
