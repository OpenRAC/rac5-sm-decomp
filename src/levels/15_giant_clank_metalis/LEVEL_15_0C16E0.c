/* RAC5 role
 * Symbol: func_0C16E0
 * Name: UpdateAndTessellateRefractingDebris
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Batch callback of the burst particles. It ages each particle by
 *   1/30 second, removes it when age times rate passes one, and applies
 *   gravity, velocity and the turning step. The particle becomes a rectangle
 *   on the screen with a half size of at most 20, cut at the edges of the
 *   picture. It is written as a fan of six vertices whose texture position is
 *   the screen position itself; the middle vertex has the color of the
 *   particle and a texture position moved by the turned axis, which bends the
 *   picture inside. It returns the number of vertices written.
 * Evidence: No direct call exists; LEVEL_15:0x0C21A8 registers this address
 *   for 60-byte particles, and the accepted LEVEL_15:0x0C2218 fills the same
 *   record (age, age step, position, velocity, gravity, color, size, axis,
 *   spin). Width and height of the context bound the texture positions, so the
 *   texture is a picture of the size of the screen; that it is the frame drawn
 *   before is inferred.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0C16E0, LEVEL_21.REL + 0x0C16E0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0C16E0 */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    float gravity;
    unsigned int color;
    float size;
    float cosine;
    float sine;
    float turn_cosine;
    float turn_sine;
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
    unsigned short width;
    unsigned short height;
} Settings;

#define SET_TEXTURE(vertex, texture) \
    (vertex)->u = (float)((texture) & 0xFFFF); \
    (vertex)->v = (float)(((texture) >> 16) & 0xFFFF); \
    (vertex)->q = 1.0f

#define SET_COLOR(vertex, color) \
    (vertex)->r = (float)((color) & 0xFF) * 0.5f; \
    (vertex)->g = (float)(((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(vertex, px, py, pz) \
    (vertex)->x = (px); \
    (vertex)->y = (py); \
    (vertex)->z = (pz); \
    (vertex)->w = 1.0f

#define SET_VERTEX(vertex, address, texture, color, px, py, pz) \
    do { \
        (vertex) = (address); \
        SET_TEXTURE(vertex, texture); \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, px, py, pz); \
    } while (0)

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(a - b)) * 0.5f;
}

static __inline__ int MinInt(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int MaxInt(int a, int b)
{
    return a > b ? a : b;
}

int func_0C16E0(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    int last_column = settings->width - 1;
    Vertex *vertex = out;
    Vertex *end = out + capacity;
    int last_row = settings->height - 1;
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
        Particle *particle;
        Particle *last;
        int room = end - vertex;

        if (room < batch->count * 6) {
            batch->count = room / 6;
            if (batch->count == 0)
                continue;
        }
        first = batch->particles + batch->first;
        last = first + batch->count;
        particle = first;
        do {
            float age = particle->age + 0.033333335f;
            float left = 1.0f - age * particle->rate;
            float cosine, sine, size, fall, turn_sine, turn_cosine, turned_sine, turned_cosine;
            float x, y, z;
            float clip_x, clip_y, clip_z, clip_w, inverse, screen_x, screen_y, screen_z;
            float radius, half_width, half_height, distance_x, distance_y, pull;
            int x0, y0, x1, y1, depth, middle_x, middle_y, center_u, center_v;
            unsigned int center, corner0, corner1, corner2, corner3;
            Vertex *corner;

            if (left < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    last--;
                    *particle = *last;
                }
                continue;
            }
            fall = particle->velocity.y + particle->gravity;
            x = particle->position.x + particle->velocity.x;
            y = particle->position.y + fall;
            z = particle->position.z + particle->velocity.z;
            cosine = particle->cosine;
            sine = particle->sine;
            turn_sine = particle->turn_sine;
            turn_cosine = particle->turn_cosine;
            turned_cosine = turn_cosine * cosine - turn_sine * sine;
            turned_sine = turn_cosine * sine + turn_sine * cosine;
            size = particle->size * left;
            particle->age = age;
            particle->velocity.y = fall;
            particle->position.x = x;
            particle->position.y = y;
            particle->position.z = z;
            particle->cosine = turned_cosine;
            particle->sine = turned_sine;
            /* Skips the particle when it is behind the camera or completely off the screen. */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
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
                half_width = Min(scale_x * radius, 20.0f);
                half_height = Min(scale_y * radius, 20.0f);
                x0 = center_x + screen_x - half_width;
                y0 = center_y + screen_y - half_height;
                x1 = center_x + screen_x + half_width;
                y1 = center_y + screen_y + half_height;
                depth = center_z + screen_z;
                distance_x = __builtin_fabsf(screen_x) - half_width;
                distance_y = __builtin_fabsf(screen_y) - half_height;
                if (limit_x < distance_x || limit_y < distance_y)
                    goto next;
            } while (0);
            x0 = MaxInt(x0, 0);
            y0 = MaxInt(y0, 0);
            y1 = MinInt(y1, last_row);
            x1 = MinInt(x1, last_column);
            middle_y = (y0 + y1) >> 1;
            middle_x = (x0 + x1) >> 1;
            pull = 1.0f - left * left;
            center_v = middle_y + (int)((middle_y - y0) * sine * pull);
            center_u = middle_x + (int)((middle_x - x0) * cosine * pull);
            center = center_u | center_v << 16;
            corner0 = x0 | y0 << 16;
            corner1 = x0 | y1 << 16;
            corner2 = x1 | y1 << 16;
            corner3 = x1 | y0 << 16;
            SET_VERTEX(corner, vertex, center, particle->color, middle_x, middle_y, depth);
            SET_VERTEX(corner, vertex + 1, corner0, 0xFFFFFFFF, x0, y0, depth);
            SET_VERTEX(corner, vertex + 2, corner1, 0xFFFFFFFF, x0, y1, depth);
            SET_VERTEX(corner, vertex + 3, corner2, 0xFFFFFFFF, x1, y1, depth);
            SET_VERTEX(corner, vertex + 4, corner3, 0xFFFFFFFF, x1, y0, depth);
            SET_VERTEX(corner, vertex + 5, corner0, 0xFFFFFFFF, x0, y0, depth);
            vertex += 6;
        next:
            particle++;
        } while (particle != last);
        batch->count = last - first;
        batch->first = first - batch->particles;
    }
    return vertex - out;
}
