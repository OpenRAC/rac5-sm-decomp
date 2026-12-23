/* RAC5 role
 * Symbol: func_1E4528
 * Name: DrawSpinningParticles
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Batch callback of a sprite effect. For every particle of every
 *   batch it lowers the time left, applies drag, moves the particle and turns
 *   it by its stored angle step; a particle whose time is over is replaced by
 *   the last one of its batch. A living particle is projected with the view
 *   matrix, skipped when it is behind the camera or off the screen, and
 *   written as six vertices of one turned quad whose first and last vertex are
 *   invisible. The size grows with the time value and the opacity fades out at
 *   the end. Returns the number of vertices written, never more than the given
 *   capacity.
 * Evidence: The batch list, the view with its limits and scales, and the
 *   texture size are the same arguments as in the accepted sprite callbacks
 *   LEVEL_04:0x1FD8E8 and LEVEL_08:0x22CCD0. The particle keeps the cosine and
 *   sine of its angle and of its angle step, and the kind record holds size,
 *   drag, growth, fade and color. Which effect registers this callback is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E4528, LEVEL_02.REL + 0x1F91C0,
 *   LEVEL_03.REL + 0x1FB4B8 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E4528 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x14];
    float size;
    char pad_18[0xC];
    float drag;
    float life_step;
    int pad_2C;
    float growth;
    float fade;
    unsigned int color;
    float alpha;
} Settings;

typedef struct {
    float life;
    Vec3 position;
    const Settings *settings;
    Vec3 velocity;
    float cosine;
    float sine;
    float step_cosine;
    float step_sine;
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

/* Copies a vector into three floats. */
#define LOAD_VECTOR(vx, vy, vz, vector) \
    { \
        (vx) = (vector).x; \
        (vy) = (vector).y; \
        (vz) = (vector).z; \
    }

/* Fills one vertex from packed texel coordinates, a packed color and a whole-number position. */
#define WRITE_VERTEX(vertex, address, texel, color, px, py, pz) \
    do { \
        (vertex) = (address); \
        (vertex)->u = (texel) & 0xFFFF; \
        (vertex)->v = ((texel) >> 16) & 0xFFFF; \
        (vertex)->q = 1.0f; \
        (vertex)->red = ((color) & 0xFF) * 0.5f; \
        (vertex)->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        (vertex)->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        (vertex)->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        (vertex)->x = (px); \
        (vertex)->y = (py); \
        (vertex)->z = (pz); \
        (vertex)->w = 1.0f; \
    } while (0)

int func_1E4528(Vertex *vertices, int capacity, Batch *list, const Context *context)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    const View *view = context->view;
    unsigned int width = context->width;
    unsigned int height = context->height << 16;
    unsigned int size = width | height;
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
        int room = end - out;

        if (room < batch->count * 6) {
            batch->count = room / 6;
            if (batch->count == 0) {
                continue;
            }
        }
        particle = batch->records + batch->first;
        stop = particle + batch->count;
        do {
            const Settings *settings = particle->settings;
            float life = particle->life - settings->life_step;

            if (life < 0.0f) {
                stop--;
                *particle = *stop;
            } else {
                float vx;
                float vy;
                float vz;
                float step_sine;
                float step_cosine;
                float full;
                float x;
                float y;
                float z;
                float cosine;
                float sine;
                float radius;
                float opacity;
                int left_x, left_y, top_x, top_y, bottom_x, bottom_y, right_x, right_y;
                int depth;
                unsigned int color;
                Vertex *start;
                Vertex *corner;

                particle->life = life;
                vx = particle->velocity.x * settings->drag;
                vy = particle->velocity.y * settings->drag;
                vz = particle->velocity.z * settings->drag;
                particle->velocity.x = vx;
                particle->velocity.z = vz;
                particle->velocity.y = vy;
                particle->position.x += vx;
                particle->position.y += vy;
                particle->position.z += vz;
                LOAD_VECTOR(x, y, z, particle->position);
                full = 1.0f;
                opacity = Min(settings->fade * life, full);
                radius = settings->size + settings->growth * life;
                step_sine = particle->step_sine;
                step_cosine = particle->step_cosine;
                cosine = step_cosine * particle->cosine - step_sine * particle->sine;
                sine = step_cosine * particle->sine + step_sine * particle->cosine;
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
                    float cos_width;
                    float sin_width;
                    float cos_height;
                    float sin_height;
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
                    cos_width = cosine * half_width;
                    sin_width = sine * half_width;
                    sin_height = sine * half_height;
                    cos_height = cosine * half_height;
                    screen_x = center_x + dx;
                    screen_y = center_y + dy;
                    over_x = fabsf(dx) - fabsf(cos_width) - fabsf(sin_width);
                    over_y = fabsf(dy) - fabsf(sin_height) - fabsf(cos_height);
                    left_x = (int)(screen_x - cos_width - sin_width);
                    left_y = (int)(screen_y - sin_height + cos_height);
                    top_x = (int)(screen_x - cos_width + sin_width);
                    top_y = (int)(screen_y - sin_height - cos_height);
                    bottom_x = (int)(screen_x + cos_width - sin_width);
                    bottom_y = (int)(screen_y + sin_height + cos_height);
                    right_x = (int)(screen_x + cos_width + sin_width);
                    right_y = (int)(screen_y + sin_height - cos_height);
                    depth = (int)(center_z + dz);
                    if (over_x > limit_x) {
                        goto next;
                    }
                    if (over_y > limit_y) {
                        goto next;
                    }
                } while (0);
                color = settings->color | ((int)(settings->alpha * opacity) << 24);
                /* a strip of four corners, with an invisible vertex at each end */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 68 of 785 words differ */
                    WRITE_VERTEX(corner, out, 0, 0, left_x, left_y, depth);
                    WRITE_VERTEX(start, out + 1, 0, color, left_x, left_y, depth);
                    WRITE_VERTEX(corner, out + 2, height, color, top_x, top_y, depth);
                    WRITE_VERTEX(corner, out + 3, width, color, bottom_x, bottom_y, depth);
                    WRITE_VERTEX(corner, out + 4, size, color, right_x, right_y, depth);
                    WRITE_VERTEX(corner, out + 5, size, 0, right_x, right_y, depth);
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
