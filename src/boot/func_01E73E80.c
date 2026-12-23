/* RAC5 role
 * Symbol: func_01E73E80
 * Name: GCSPAR_StreckUpdateAndTesselate
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Steps and draws the particles of a streak effect. Every particle
 *   moves along the common drag direction by the speed of its kind and counts
 *   its time down; it is replaced by the last one of the block when its time
 *   is over or when it is behind the camera. A streak that is seen from the
 *   side is turned to the projected direction, projected with the view matrix,
 *   skipped when it is too near or off the screen, and written as six strip
 *   vertices of one quad whose first and last vertex are invisible. The
 *   opacity fades out when the view line gets parallel to the direction.
 *   Returns the number of vertices written, never more than the capacity.
 * Evidence: GCSPAR_StreckRegisterParticleSystem__FUi registers this address
 *   as the update function with a particle size of 0x20 bytes.
 *   GCSPAR_StreckSetDragMotion__FRC4VEC3 sets gcspar_streck_drag, and
 *   EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff fills the same records.
 *   The name follows the registration; the original name is not known.
 * Scope: SCUS_976.15, BOOT 0x01E73E80, one placement
 */

/* USA boot 0x01E73E80, 3760 bytes. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    float fade;
    float speed;
    float opacity;
} Settings;

typedef struct {
    float time;
    Vec3 position;
    unsigned int color;
    float half_width;
    float half_length;
    const Settings *settings;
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
    float camera[4][4];
    char pad_80[0x40];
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

extern Vec3 gcspar_streck_drag;
extern float fabsf(float x);
extern float sqrtf(float x);

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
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

int func_01E73E80(Vertex *vertices, int capacity, Batch *list, const Context *context)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    const View *view = context->view;
    unsigned int width = context->width;
    unsigned int height = context->height << 16;
    unsigned int size = width | height;
    float way_x = gcspar_streck_drag.x;
    float way_y = gcspar_streck_drag.y;
    float way_z = gcspar_streck_drag.z;
    float right_x = view->camera[0][0];
    float right_y = view->camera[0][1];
    float right_z = view->camera[0][2];
    float up_x = view->camera[1][0];
    float up_y = view->camera[1][1];
    float up_z = view->camera[1][2];
    float forward_x = view->camera[2][0];
    float forward_y = view->camera[2][1];
    float forward_z = view->camera[2][2];
    float eye_x = view->camera[3][0];
    float eye_y = view->camera[3][1];
    float eye_z = view->camera[3][2];
    float way_squared = way_x * way_x + way_y * way_y + way_z * way_z;
    float inverse_squared = way_squared < 1.0000001111620804e-06f ? 0.0f : 1.0f / way_squared;
    float eye_depth = eye_x * forward_x + eye_y * forward_y + eye_z * forward_z;
    float center_x = context->view->center.x;
    float center_y = context->view->center.y;
    float center_z = context->view->center.z;
    float limit_x = context->view->limit_x;
    float limit_y = context->view->limit_y;
    float scale_x = context->view->scale_x;
    float scale_y = context->view->scale_y;
    float m00 = context->view->matrix[0][0];
    float m01 = context->view->matrix[0][1];
    float m02 = context->view->matrix[0][2];
    float m03 = context->view->matrix[0][3];
    float m10 = context->view->matrix[1][0];
    float m11 = context->view->matrix[1][1];
    float m12 = context->view->matrix[1][2];
    float m13 = context->view->matrix[1][3];
    float m20 = context->view->matrix[2][0];
    float m21 = context->view->matrix[2][1];
    float m22 = context->view->matrix[2][2];
    float m23 = context->view->matrix[2][3];
    float m30 = context->view->matrix[3][0];
    float m31 = context->view->matrix[3][1];
    float m32 = context->view->matrix[3][2];
    float m33 = context->view->matrix[3][3];
    Batch *batch;

    for (batch = list->next; batch != list; batch = batch->next) {
        Particle *first;
        Particle *particle;
        Particle *stop;
        int room = end - out;

        if (room < batch->count * 6) {
            batch->count = room / 6;
            if (batch->count == 0) {
                continue;
            }
        }
        first = batch->records + batch->first;
        stop = first + batch->count;
        particle = first;
        do {
            const Settings *settings = particle->settings;
            Vec3 *position = &particle->position;
            float x = position->x + way_x * settings->speed;
            float y = position->y + way_y * settings->speed;
            float z = position->z + way_z * settings->speed;
            float time = particle->time;
            float half_length = particle->half_length;

            if (x * forward_x + y * forward_y + z * forward_z - eye_depth < 0.0f || time < 0.0f) {
                stop--;
                *particle = *stop;
            } else {
                float to_x;
                float to_y;
                float to_z;
                float side_x;
                float side_y;
                float side_z;
                float squared;
                float fade;

                particle->time = time - 1.0f;
                position->x = x;
                position->y = y;
                position->z = z;
                to_x = x - eye_x;
                to_y = y - eye_y;
                to_z = z - eye_z;
                side_x = to_y * way_z - to_z * way_y;
                side_y = to_z * way_x - to_x * way_z;
                side_z = to_x * way_y - to_y * way_x;
                squared = side_x * side_x + side_y * side_y + side_z * side_z;
                fade = settings->fade * squared * inverse_squared;
                if (fade > 0.0f) {
                    float inverse_side = 1.0f / sqrtf(squared);
                    float cosine = inverse_side * (side_x * right_x + side_y * right_y + side_z * right_z);
                    float sine = inverse_side * (side_x * up_x + side_y * up_y + side_z * up_z);
                    float half_width = particle->half_width;
                    int left_x, left_y, top_x, top_y, bottom_x, bottom_y, end_x, end_y;
                    int depth;
                    unsigned int color;
                    Vertex *start;
                    Vertex *corner;

                    /* projects the streak and leaves when it is in front of the near plane or outside the screen */
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                        float px = x * m00 + y * m10 + z * m20 + m30;
                        float py = x * m01 + y * m11 + z * m21 + m31;
                        float pz = x * m02 + y * m12 + z * m22 + m32;
                        float pw = x * m03 + y * m13 + z * m23 + m33;
                        float inverse;
                        float dx;
                        float dy;
                        float dz;
                        float cos_width;
                        float sin_width;
                        float cos_height;
                        float sin_height;
                        float wide;
                        float tall;
                        float screen_x;
                        float screen_y;
                        float over_x;
                        float over_y;

                        if (pw < (half_length < half_width ? half_width : half_length)) {
                            goto next;
                        }
                        inverse = 1.0f / pw;
                        wide = half_width * inverse;
                        tall = half_length * inverse;
                        dx = px * inverse;
                        dy = py * inverse;
                        dz = pz * inverse;
                        cos_width = cosine * (scale_x * wide);
                        sin_width = sine * (scale_x * tall);
                        sin_height = sine * (scale_y * wide);
                        cos_height = cosine * (scale_y * tall);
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
                        end_x = (int)(screen_x + cos_width + sin_width);
                        end_y = (int)(screen_y + sin_height - cos_height);
                        depth = (int)(center_z + dz);
                        if (over_x > limit_x) {
                            goto next;
                        }
                        if (over_y > limit_y) {
                            goto next;
                        }
                    } while (0);
                    color = particle->color | ((int)(settings->opacity * Min(fade, 1.0f)) << 24);
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 137 of 940 words differ */
                        WRITE_VERTEX(corner, out, 0, 0, left_x, left_y, depth);
                        WRITE_VERTEX(start, out + 1, 0, color, left_x, left_y, depth);
                        WRITE_VERTEX(corner, out + 2, height, color, top_x, top_y, depth);
                        WRITE_VERTEX(corner, out + 3, width, color, bottom_x, bottom_y, depth);
                        WRITE_VERTEX(corner, out + 4, size, color, end_x, end_y, depth);
                        WRITE_VERTEX(corner, out + 5, size, 0, end_x, end_y, depth);
                    } while (0);
                    out += 6;
                }
            next:
                particle++;
            }
        } while (particle != stop);
        batch->count = stop - first;
        batch->first = first - batch->records;
    }
    return out - vertices;
}
