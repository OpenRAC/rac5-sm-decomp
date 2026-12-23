/* RAC5 role
 * Symbol: func_1E34D0
 * Name: DrawSpinningSprites
 * Kind: descriptive
 * Subsystem: Particles / Rendering
 * Confidence: high
 * Behavior: Lowers the life of every particle of a list of batches by the
 *   rate of its settings and replaces a dead particle by the last one of its
 *   batch. Turns the sprite direction of a living particle by its step,
 *   computes its size and fade from the life, projects it with the view matrix
 *   and skips it when it is nearer than its radius or outside the screen
 *   limits. Writes a strip of six vertices for each visible sprite and returns
 *   the number of vertices written, never more than the given capacity.
 * Evidence: The accepted function at 0x1E4190 registers this address as the
 *   callback for 36-byte particles with six vertices each. The settings hold
 *   the rate, size range, gain and split color that the function at 0x1E40C0
 *   derives from a 28-byte description. Which effect uses this particle type
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E34D0, LEVEL_02.REL + 0x1F8168,
 *   LEVEL_03.REL + 0x1FA460 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E34D0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float duration;
    float damping;
    float upper;
    float lower;
    unsigned int color;
    float start;
    float end;
    float rate;
    float difference;
    float gain;
    unsigned int rgb;
    float alpha;
    float slope;
} Settings;

typedef struct {
    float life;
    Vec3 position;
    const Settings *settings;
    float cosine;
    float sine;
    float cosine_step;
    float sine_step;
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

/* The smaller of two values without a branch. */
static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* Fills one 48-byte vertex: texture position, half-range color and screen position. */
#define WRITE_CORNER(vertex, address, texture, color, left, top, depth) \
    do { \
        (vertex) = (address); \
        (vertex)->u = (texture) & 0xFFFF; \
        (vertex)->v = ((texture) >> 16) & 0xFFFF; \
        (vertex)->q = 1.0f; \
        (vertex)->red = ((color) & 0xFF) * 0.5f; \
        (vertex)->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        (vertex)->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        (vertex)->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        (vertex)->x = (left); \
        (vertex)->y = (top); \
        (vertex)->z = (depth); \
        (vertex)->w = 1.0f; \
    } while (0)

int func_1E34D0(Vertex *vertices, int capacity, Batch *list, const Context *context)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    const View *view = context->view;
    unsigned int right_texture = context->width;
    unsigned int bottom_texture = context->height << 16;
    unsigned int far_texture = right_texture | bottom_texture;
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

        if (end - out < batch->count * 6) {
            batch->count = (end - out) / 6;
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
                float cosine;
                float sine;
                float fade;
                float sine_step;
                int x0, y0;
                int x1, y1;
                int x2, y2;
                int x3, y3;
                int depth;
                int alpha;
                unsigned int color;
                Vertex *start;
                Vertex *first;
                Vertex *corner;

                particle->life = life;
                fade = Min(1.0f, settings->gain * life);
                radius = settings->lower + settings->difference * life;
                sine_step = particle->sine_step;
                cosine = particle->cosine_step * particle->cosine - sine_step * particle->sine;
                sine = particle->cosine_step * particle->sine + sine_step * particle->cosine;
                x = particle->position.x;
                y = particle->position.y;
                z = particle->position.z;
                particle->sine = sine;
                particle->cosine = cosine;
                /* projects the sprite and leaves when it is in front of the near plane or outside the screen */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 32 bytes longer */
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
                    float width_cosine;
                    float width_sine;
                    float height_cosine;
                    float height_sine;
                    float screen_x;
                    float screen_y;
                    float over_x;
                    float over_y;

                    if (pw < radius) {
                        goto next;
                    }
                    inverse = 1.0f / pw;
                    sprite_size = radius * inverse;
                    dz = pz * inverse;
                    half_width = scale_x * sprite_size;
                    half_height = scale_y * sprite_size;
                    width_sine = sine * half_width;
                    dy = py * inverse;
                    height_sine = sine * half_height;
                    width_cosine = cosine * half_width;
                    height_cosine = cosine * half_height;
                    dx = px * inverse;
                    over_y = fabsf(dy) - fabsf(height_sine) - fabsf(height_cosine);
                    over_x = fabsf(dx) - fabsf(width_cosine) - fabsf(width_sine);
                    screen_x = center_x + dx;
                    screen_y = center_y + dy;
                    x0 = (int)(screen_x - width_cosine - width_sine);
                    y0 = (int)(screen_y - height_sine + height_cosine);
                    x1 = (int)(screen_x - width_cosine + width_sine);
                    y1 = (int)(screen_y - height_sine - height_cosine);
                    x2 = (int)(screen_x + width_cosine - width_sine);
                    y2 = (int)(screen_y + height_sine + height_cosine);
                    x3 = (int)(screen_x + width_cosine + width_sine);
                    y3 = (int)(screen_y + height_sine - height_cosine);
                    depth = (int)(center_z + dz);
                    if (over_x > limit_x) {
                        goto next;
                    }
                    if (over_y > limit_y) {
                        goto next;
                    }
                } while (0);
                alpha = (int)(settings->alpha * fade);
                color = settings->rgb | (alpha << 24);
                /* a strip of two triangles between two invisible corners */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 63 of 763 words differ */
                    WRITE_CORNER(start, out, 0, 0, x0, y0, depth);
                    WRITE_CORNER(first, out + 1, 0, color, x0, y0, depth);
                    WRITE_CORNER(corner, out + 2, bottom_texture, color, x1, y1, depth);
                    WRITE_CORNER(corner, out + 3, right_texture, color, x2, y2, depth);
                    WRITE_CORNER(corner, out + 4, far_texture, color, x3, y3, depth);
                    WRITE_CORNER(corner, out + 5, far_texture, 0, x3, y3, depth);
                } while (0);
                out += 6;
            next:
                particle++;
            }
        } while (particle != stop);
        batch->count = stop - (batch->records + batch->first);
    }
    return out - vertices;
}
