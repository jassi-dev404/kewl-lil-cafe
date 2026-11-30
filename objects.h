#ifndef OBJECTS_H
#define OBJECTS_H

#include "box2d/box2d.h"
#include "raylib.h"

typedef struct {
    Image img;
    Texture2D tex;
    b2BodyId body;
    bool pickedUp;
    b2Vec2 grabLocal;
} SimImage;

typedef struct {
    b2WorldId worldId;
    SimImage items[32];
    int item_count;
} SimWorld;

void init_objects(SimWorld *sim, int screenWidth, int screenHeight, int *pixels, int x_grid, int y_grid, int liquid_w, float speed);
void add_image(SimWorld *sim, const char *path, float imgScale, float x, float y, float tilt, bool isDynamic);
void update_objects(SimWorld *sim, float speed);
void draw_objects(SimWorld *sim, int *pixels, int *shovel_touches, int x_grid, int y_grid, int liquid_w, float speed);
void unload_objects(SimWorld *sim);

#endif
