/* RAC5 role
 * Symbol: func_1FD8E8
 * Name: DrawFadingSprites
 * Kind: descriptive
 * Subsystem: Particles / Rendering
 * Confidence: high
 * Behavior: Moves every particle of a list of batches by its velocity,
 *   lowers its life by its rate and replaces a dead particle by the last one
 *   of its batch. Projects each living particle with the view matrix, skips it
 *   when it is nearer than its radius or outside the screen limits, and writes
 *   two sprite corners with texture size, faded color, position and depth.
 *   Returns the number of vertices written, never more than the given
 *   capacity.
 * Evidence: The accepted function at 0x1FE0C0 registers this address as the
 *   callback for 44-byte particles with two vertices each. The view record
 *   supplies a 4x4 matrix, a screen center, two limits and two scales, and the
 *   output has 48-byte vertices. Which effect uses this particle type is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1FD8E8; one complete USA placement
 */

/* LEVEL_04.REL:0x1FD8E8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    float radius;
} Settings;

typedef struct {
    float life;
    Vec3 position;
    const Settings *settings;
    float rate;
    Vec3 velocity;
    unsigned int color;
    float scale;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *records;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float matrix[4][4];
    char pad_40[0x80];
    Vec3 center;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    const View *view;
    unsigned short width;
    unsigned short height;
} Context;

typedef struct {
    float u, v, q, pad_0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

extern float fabsf(float x);

#define SET_POSITION(vertex, left, top, depth) \
    (vertex)->x = (left); \
    (vertex)->y = (top); \
    (vertex)->z = (depth); \
    (vertex)->w = 1.0f

#define SET_COLOR(vertex, color) \
    (vertex)->red = ((color) & 0xFF) * 0.5f; \
    (vertex)->green = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->alpha = (((color) & 0xFF000000) >> 24) * 0.5f

/* The first corner starts the sprite, the second one closes it. */
#define WRITE_FIRST_CORNER(vertex, left, top, depth, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 8 bytes shorter */ \
        (vertex)->u = 0.0f; \
        (vertex)->v = 0.0f; \
        SET_POSITION(vertex, left, top, depth); \
        SET_COLOR(vertex, color); \
    } while (0)

#define FINISH_CORNER(vertex, right, bottom, depth, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 21 of 460 words differ */ \
        (vertex)->q = 1.0f; \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, right, bottom, depth); \
    } while (0)

#define WRITE_SECOND_CORNER(vertex, size, right, bottom, depth, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 49 of 460 words differ */ \
        (vertex)->u = (size) & 0xFFFF; \
        (vertex)->v = ((size) >> 16) & 0xFFFF; \
        FINISH_CORNER(vertex, right, bottom, depth, color); \
    } while (0)

int func_1FD8E8(Vertex *vertices, int capacity, Batch *list, const Context *context)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    const View *view = context->view;
    unsigned int size = context->width | (context->height << 16);
    float center_x = view->center.x;
    float center_y = view->center.y;
    float center_z = view->center.z;
    float limit_x = view->limit_x;
    float limit_y = view->limit_y;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m00 = view->matrix[0][0];
    float m01 = view->matrix[0][1];
    float m02 = view->matrix[0][2];
    float m03 = view->matrix[0][3];
    float m10 = view->matrix[1][0];
    float m11 = view->matrix[1][1];
    float m12 = view->matrix[1][2];
    float m13 = view->matrix[1][3];
    float m20 = view->matrix[2][0];
    float m21 = view->matrix[2][1];
    float m22 = view->matrix[2][2];
    float m23 = view->matrix[2][3];
    float m30 = view->matrix[3][0];
    float m31 = view->matrix[3][1];
    float m32 = view->matrix[3][2];
    float m33 = view->matrix[3][3];
    Batch *batch;

    for (batch = list->next; batch != list; batch = batch->next) {
        Particle *particle;
        Particle *stop;

        if (end - out < batch->count * 2) {
            batch->count = (end - out) / 2;
            if (batch->count == 0) {
                continue;
            }
        }
        particle = batch->records + batch->first;
        stop = particle + batch->count;
        do {
            const Settings *settings = particle->settings;
            float life = particle->life - particle->rate;

            if (life < 0.0f) {
                stop--;
                *particle = *stop;
            } else {
                float x;
                float y;
                float z;
                float radius;
                int left;
                int top;
                int right;
                int bottom;
                int depth;
                int alpha;
                unsigned int color;
                Vertex *corner;

                particle->position.x += particle->velocity.x;
                particle->position.y += particle->velocity.y;
                particle->position.z += particle->velocity.z;
                particle->life = life;
                x = particle->position.x;
                y = particle->position.y;
                z = particle->position.z;
                radius = settings->radius;
                radius *= particle->scale;
                /* projects the sprite and leaves when it is in front of the near plane or outside the screen */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes longer */
                    float px = x * m00 + y * m10 + z * m20 + m30;
                    float py = x * m01 + y * m11 + z * m21 + m31;
                    float pz = x * m02 + y * m12 + z * m22 + m32;
                    float pw = x * m03 + y * m13 + z * m23 + m33;
                    float inverse;
                    float sprite_size;
                    float dx;
                    float dy;
                    float dz;
                    float half_width;
                    float half_height;
                    float screen_x;
                    float screen_y;
                    float over_x;
                    float over_y;

                    if (pw < radius) {
                        goto next;
                    }
                    inverse = 1.0f / pw;
                    sprite_size = radius * inverse;
                    dx = px * inverse;
                    dy = py * inverse;
                    dz = pz * inverse;
                    half_width = scale_x * sprite_size;
                    half_height = scale_y * sprite_size;
                    screen_x = center_x + dx;
                    screen_y = center_y + dy;
                    left = (int)(screen_x - half_width);
                    top = (int)(screen_y - half_height);
                    right = (int)(screen_x + half_width);
                    bottom = (int)(screen_y + half_height);
                    depth = (int)(center_z + dz);
                    over_x = fabsf(dx) - half_width;
                    over_y = fabsf(dy) - half_height;
                    if (over_x > limit_x) {
                        goto next;
                    }
                    if (over_y > limit_y) {
                        goto next;
                    }
                } while (0);
                alpha = (int)(((particle->color >> 24) & 0xFF) * life);
                color = (particle->color & 0xFFFFFF) | (alpha << 24);
                WRITE_FIRST_CORNER(out, left, top, depth, color);
                corner = out + 1;
                WRITE_SECOND_CORNER(corner, size, right, bottom, depth, color);
                out += 2;
            next:
                particle++;
            }
        } while (particle != stop);
        batch->count = stop - (batch->records + batch->first);
    }
    return out - vertices;
}
