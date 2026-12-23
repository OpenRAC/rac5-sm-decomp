/* RAC5 role
 * Symbol: func_1A5150
 * Name: DrawRotatedFadingParticles
 * Kind: descriptive
 * Subsystem: Particles / Sprite geometry
 * Confidence: high
 * Behavior: Batch callback of an effect with rotated sprites. For every
 *   particle it moves the size between its start and end value and the alpha
 *   toward zero with the elapsed time, projects the position, skips the
 *   particle when it is in front of the near distance or outside the screen
 *   limits, and writes a strip of six vertices whose first and last vertex are
 *   invisible. During the first quarter of the time it also draws a glow
 *   sprite that shrinks to nothing. It stores the first index and the count of
 *   each batch and returns the number of vertices written.
 * Evidence: The accepted caller at 0x1B1DC8 registers this address with a
 *   record size of 60 bytes, the step of the particle loop. cosf and sinf turn
 *   the corners by the angle at 0x28, func_094C78 draws one sprite for the
 *   views selected by D_001E5374 with the texture in D_001F7D48, and the view
 *   and vertex layouts are those of the sister callback at 0x1E34D0. The
 *   meaning of the fields at 0x0C, 0x14, 0x24 and 0x2C is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1A5150; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1A5150 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float pad_0C;
    float glow_size;
    char pad_14[4];
    unsigned int glow_color;
    unsigned int color;
    float time;
    char pad_24[4];
    float angle;
    char pad_2C[4];
    float start_size;
    float end_size;
    int alpha;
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

extern unsigned int D_001E5374;
extern unsigned int D_001F7D48;

extern float fabsf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern void func_094C78(Vec3 *position, unsigned int texture, int color, int mode, float width, float height);

static __inline__ float Lerp(float from, float to, float time)
{
    return (to - from) * time + from;
}

static __inline__ int LerpInt(int from, int to, float time)
{
    return (int)((float)(to - from) * time) + from;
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

int func_1A5150(Vertex *vertices, int capacity, Batch *list, const Context *context)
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
        Particle *first;
        Particle *particle;
        Particle *stop;

        if (end - out < batch->count * 6) {
            batch->count = (end - out) / 6;
            if (batch->count == 0) {
                continue;
            }
        }
        first = batch->records + batch->first;
        stop = first + batch->count;
        particle = first;
        do {
            int alpha = LerpInt(particle->alpha, 0, particle->time);
            float size = Lerp(particle->start_size, particle->end_size, particle->time);
            unsigned int color = (particle->color & 0xFFFFFF) | (alpha << 24);
            int x0, y0;
            int x1, y1;
            int x2, y2;
            int x3, y3;
            int depth;
            Vertex *start;
            Vertex *first_corner;
            Vertex *corner;

            /* projects the sprite and leaves when it is in front of the near plane or outside the screen */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 32 bytes longer */
                float x = particle->position.x;
                float y = particle->position.y;
                float z = particle->position.z;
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
                float screen_z;
                float over_x;
                float over_y;
                float near_x, near_y, far_x, far_y;

                if (pw < size) {
                    goto next;
                }
                inverse = 1.0f / pw;
                sprite_size = size * inverse;
                dx = px * inverse;
                dy = py * inverse;
                dz = pz * inverse;
                screen_z = center_z + dz;
                half_width = scale_x * sprite_size;
                width_cosine = cosf(particle->angle) * half_width;
                half_height = scale_y * sprite_size;
                screen_x = center_x + dx;
                screen_y = center_y + dy;
                height_sine = sinf(particle->angle) * half_height;
                width_sine = sinf(particle->angle) * half_width;
                height_cosine = cosf(particle->angle) * half_height;
                over_x = fabsf(dx) - fabsf(width_cosine) - fabsf(width_sine);
                over_y = fabsf(dy) - fabsf(height_sine) - fabsf(height_cosine);
                near_y = screen_y - height_sine;
                far_y = screen_y + height_sine;
                near_x = screen_x - width_cosine;
                far_x = screen_x + width_cosine;
                x0 = (int)(near_x - width_sine);
                y0 = (int)(near_y + height_cosine);
                x1 = (int)(near_x + width_sine);
                y1 = (int)(near_y - height_cosine);
                x2 = (int)(far_x - width_sine);
                y2 = (int)(far_y + height_cosine);
                x3 = (int)(far_x + width_sine);
                y3 = (int)(far_y - height_cosine);
                depth = (int)screen_z;
                if (over_x > limit_x) {
                    goto next;
                }
                if (over_y > limit_y) {
                    goto next;
                }
            } while (0);
            /* a strip of two triangles between two invisible corners */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 52 of 800 words differ */
                WRITE_CORNER(start, out, 0, 0, x0, y0, depth);
                WRITE_CORNER(first_corner, out + 1, 0, color, x0, y0, depth);
                WRITE_CORNER(corner, out + 2, bottom_texture, color, x1, y1, depth);
                WRITE_CORNER(corner, out + 3, right_texture, color, x2, y2, depth);
                WRITE_CORNER(corner, out + 4, far_texture, color, x3, y3, depth);
                WRITE_CORNER(corner, out + 5, far_texture, 0, x3, y3, depth);
            } while (0);
            out += 6;
            if (particle->time < 0.25f) {
                float glow = Lerp(particle->start_size, 0.0f, particle->time * 4.0f);
                unsigned int tint = (particle->glow_color & 0xFFFFFF) | (alpha << 24);

                D_001E5374 = 0xFFFFFFFF;
                func_094C78(&particle->position, D_001F7D48, tint, 0, glow, glow);
            }
        next:
            particle++;
        } while (particle != stop);
        batch->first = first - batch->records;
        batch->count = stop - first;
    }
    return out - vertices;
}
