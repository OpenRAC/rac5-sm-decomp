/* RAC5 role
 * Symbol: func_0EBCA0
 * Name: DrawScreenDistortion
 * Kind: descriptive
 * Subsystem: Effects / Distortion
 * Confidence: medium
 * Behavior: Batch callback of a distortion effect. It moves every particle
 *   by its speed for one thirtieth of a second and lowers its life; a finished
 *   one is removed by moving the start of the batch or by copying the last
 *   particle over it. A visible particle whose extent on the screen is below
 *   85 is written as a strip of seven vertices around its screen position. The
 *   corners take the texture at their own place on the screen without alpha,
 *   the center takes it from a shifted place with an alpha that grows with the
 *   extent. Returns the number of vertices written.
 * Evidence: The accepted LEVEL_01:0x0EBA78 registers this address for
 *   records of 36 bytes, and LEVEL_01:0x0EBAE8 fills the life, position, speed
 *   and the two random shift values; no direct call exists. The texture
 *   corners are the screen position times 0.25 and 0.3077 plus 128, which
 *   points to a reduced copy of the picture as texture; that the result looks
 *   like a heat haze is an inference.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0EBCA0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0EBCA0 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float life;
    Vec3 position;
    Vec3 speed;
    float shift_u;
    float shift_v;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    float m[4][4];
    char pad_40[0x80];
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
} View;

typedef struct {
    View *view;
} Settings;

extern unsigned int func_1FF5F0(float value);

static __inline__ unsigned int PackUv(unsigned int u, unsigned int v)
{
    return u | (v << 16);
}

static __inline__ unsigned short ToU(float x)
{
    return (int)(x * 0.25f);
}

static __inline__ unsigned short ToV(float y)
{
    return (int)(y * 0.3076923191547394f);
}

#define SET_VERTEX(VERTEX, UV, COLOR, X, Y, Z) \
    do { \
        Vertex *corner = (VERTEX); \
 \
        corner->u = (UV) & 0xFFFF; \
        corner->v = ((UV) >> 16) & 0xFFFF; \
        corner->q = 1.0f; \
        corner->r = ((COLOR) & 0xFF) * 0.5f; \
        corner->g = (((COLOR) & 0xFF00) >> 8) * 0.5f; \
        corner->b = (((COLOR) & 0xFF0000) >> 16) * 0.5f; \
        corner->a = (((COLOR) & 0xFF000000) >> 24) * 0.5f; \
        corner->x = (X); \
        corner->y = (Y); \
        corner->z = (Z); \
        corner->w = 1.0f; \
    } while (0)

int func_0EBCA0(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    View *view = settings->view;
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first;
        Particle *last;
        Particle *particle;
        int room = end - vertex;

        if (room < batch->count * 7) {
            batch->count = room / 7;
            if (batch->count == 0)
                continue;
        }
        first = batch->particles + batch->first;
        last = first + batch->count;
        particle = first;
        do {
            float x, y, z, size, clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y;
            int middle_x, middle_y, depth, height;
            float extent, scale;
            unsigned short shift_u, shift_v, u, v, width_u, width_v;
            unsigned int color;

            if (particle->life < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    last--;
                    *particle = *last;
                }
                continue;
            }
            particle->position.x += particle->speed.x * 0.033333335f;
            particle->position.y += particle->speed.y * 0.033333335f;
            particle->position.z += particle->speed.z * 0.033333335f;
            particle->life -= 0.008333334f;
            x = particle->position.x;
            y = particle->position.y;
            z = particle->position.z;
            size = particle->life;
            /* Skips the particle when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 319 of 758 words differ */
                clip_x = x * m00 + y * m10 + z * m20 + m30;
                clip_y = x * m01 + y * m11 + z * m21 + m31;
                clip_z = x * m02 + y * m12 + z * m22 + m32;
                clip_w = x * m03 + y * m13 + z * m23 + m33;
                if (clip_w < size)
                    goto next;
                inverse = 1.0f / clip_w;
                screen_x = clip_x * inverse;
                screen_y = clip_y * inverse;
                screen_z = clip_z * inverse;
                radius = size * inverse;
                half_width = scale_x * radius;
                half_height = scale_y * radius;
                middle_x = center_x + screen_x;
                middle_y = center_y + screen_y;
                depth = center_z + screen_z;
                height = half_height;
                distance_x = __builtin_fabsf(screen_x) - half_width;
                distance_y = __builtin_fabsf(screen_y) - half_height;
                if (limit_x < distance_x || limit_y < distance_y)
                    goto next;
            } while (0);
            extent = height * 1.41f + 0.01f;
            if (extent < 85.0f) {
                scale = extent * 0.01f;
                shift_u = (int)(scale * particle->shift_u);
                shift_v = (int)(scale * particle->shift_v);
                color = (func_1FF5F0(extent * 3.0f) << 24) | 0xFFFFFF;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 94 of 758 words differ */
                    u = ToU(middle_x) + 0x80;
                    v = ToV(middle_y) + 0x80;
                    width_u = ToU(extent);
                    width_v = ToV(extent);
                    SET_VERTEX(vertex, PackUv(u, v - width_v), 0xFFFFFF, middle_x, middle_y - extent, depth);
                    SET_VERTEX(vertex + 1, PackUv(u, v - width_v), 0xFFFFFF, middle_x, middle_y - extent, depth);
                    SET_VERTEX(vertex + 2, PackUv(u + width_u, v + width_v), 0xFFFFFF, middle_x + extent, middle_y + extent, depth);
                    SET_VERTEX(vertex + 3, PackUv(u + shift_u, v + shift_v), color, middle_x, middle_y, depth);
                    SET_VERTEX(vertex + 4, PackUv(u - width_u, v + width_v), 0xFFFFFF, middle_x - extent, middle_y + extent, depth);
                    SET_VERTEX(vertex + 5, PackUv(u, v - width_v), 0xFFFFFF, middle_x, middle_y - extent, depth);
                    SET_VERTEX(vertex + 6, PackUv(u, v - width_v), 0xFFFFFF, middle_x, middle_y - extent, depth);
                } while (0);
                vertex += 7;
            }
        next:
            particle++;
        } while (particle != last);
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
    return vertex - out;
}
