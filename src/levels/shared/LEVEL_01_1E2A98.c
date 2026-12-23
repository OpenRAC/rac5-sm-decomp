/* RAC5 role
 * Symbol: func_1E2A98
 * Name: UpdateFallingSprites
 * Kind: descriptive
 * Subsystem: Particles / Render callback
 * Confidence: high
 * Behavior: Moves every particle of a list of batches by its velocity, to
 *   which it adds the gravity of the effect settings, lowers its life by the
 *   rate of the settings and replaces a dead particle by the last one of its
 *   batch. It projects each living particle with the view matrix, skips it
 *   when it is behind the camera or off the screen, and writes two sprite
 *   vertices with a size that follows the life and a color that fades below a
 *   limit. It returns the number of vertices.
 * Evidence: The accepted function at LEVEL_01:0x1E3348 registers this
 *   address as the callback for 32-byte particles with two vertices each. The
 *   vertex layout, the batch list and the screen test are those of the exact
 *   sprite callback LEVEL_04:0x1FD8E8. Which effect uses it is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E2A98, LEVEL_02.REL + 0x1F7730,
 *   LEVEL_03.REL + 0x1F9A28 and 8 more placements of this source; 11 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E2A98 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    float radius;
    char pad_10[4];
    float gravity;
    float rate;
    float growth;
    float fade;
    float red, green, blue, alpha;
} Settings;

typedef struct {
    float life;
    Vec3 position;
    const Settings *settings;
    Vec3 velocity;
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

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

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
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 16 bytes shorter */ \
        (vertex)->u = 0.0f; \
        (vertex)->v = 0.0f; \
        SET_POSITION(vertex, left, top, depth); \
        SET_COLOR(vertex, color); \
    } while (0)

#define FINISH_CORNER(vertex, right, bottom, depth, color) \
    { \
        (vertex)->q = 1.0f; \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, right, bottom, depth); \
    }

#define WRITE_SECOND_CORNER(vertex, size, right, bottom, depth, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 28 of 466 words differ */ \
        (vertex)->u = (size) & 0xFFFF; \
        (vertex)->v = ((size) >> 16) & 0xFFFF; \
        FINISH_CORNER(vertex, right, bottom, depth, color); \
    } while (0)

int func_1E2A98(Vertex *vertices, int capacity, Batch *list, const Context *context)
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
            float life = particle->life - settings->rate;

            if (life < 0.0f) {
                stop--;
                *particle = *stop;
            } else {
                float x;
                float y;
                float z;
                float radius;
                float intensity;
                int left;
                int top;
                int right;
                int bottom;
                int depth;
                unsigned int color;
                Vertex *corner;

                particle->life = life;
                particle->velocity.y += settings->gravity;
                particle->position.x += particle->velocity.x;
                particle->position.y += particle->velocity.y;
                particle->position.z += particle->velocity.z;
                x = particle->position.x;
                y = particle->position.y;
                z = particle->position.z;
                radius = settings->radius + settings->growth * life;
                intensity = Min(settings->fade * life, 1.0f);
                /* projects the sprite and leaves when it is in front of the near plane or outside the screen */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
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
                color = ((int)(settings->alpha * intensity) << 24) | ((int)(settings->blue * intensity) << 16) | ((int)(settings->green * intensity) << 8) | (int)(settings->red * intensity);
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
