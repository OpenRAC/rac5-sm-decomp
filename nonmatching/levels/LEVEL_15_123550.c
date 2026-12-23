/* RAC5 role
 * Symbol: func_123550
 * Name: UpdateAndTessellateSparkleTrail
 * Kind: descriptive
 * Subsystem: Effects / Particle callbacks
 * Confidence: medium
 * Behavior: Batch callback of a sparkle trail. For every particle it works
 *   out the fade, the size and the three color ramps from its trail
 *   settings, then places a sprite at the current time and at evenly spaced
 *   earlier marks on its path. Each sprite is projected with the view
 *   matrix, skipped when it is behind the camera or off the screen, and
 *   written as two vertices with position, color and texture corners. It
 *   shortens the batch when the vertex buffer is full and returns the
 *   number of vertices.
 * Evidence: It has the same four arguments, batch list, view layout and
 *   48-byte vertices as the other particle callbacks. The trail settings
 *   hold a rate at 0x34, a spacing at 0x38, its inverse at 0x3C, an aging
 *   factor at 0x40 and three pairs of color values from 0x44; the color
 *   bytes are scaled by one half when written.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x123550; 2 USA placements
 */

/* USA LEVEL_15.REL:0x123550, 2132 bytes, 2 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 2132 bytes; 91 differing words by position, 82 after alignment; first difference
 * +0x94. No matching credit.
 * Remaining difference: scheduling in the set-up of a particle: retail stores the size rate
 * at sp+0x60 after the loads of the blue and green rates, this source before them. Right
 * after the load at offset 0x48 of the trail retail has a free issue slot, so the original
 * had one more instruction there that disappears later.
 * Reopen with a statement that adds a copy behind that load.
 */
/* LEVEL_15:0x123550 -- batch callback of a sparkle trail: every particle leaves a row of evenly spaced sprites along its path that change color and shrink with age. Projects each one and writes two vertices per sprite; returns the number of vertices. */
typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[4];
    float size;
    char pad_08[0x10];
    int count;
    char pad_1C[0x18];
    float fade_rate;
    float spacing;
    float density;
    float aging;
    float red, red_rate;
    float green, green_rate;
    float blue, blue_rate;
} Trail;

typedef struct {
    float time;
    float start;
    Vec3 origin;
    Vec3 velocity;
    Trail *trail;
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

extern float floorf(float x);

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ unsigned int PackColor(int red, int green, int blue, int alpha)
{
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

/* One sprite corner: packed 16-bit texture coordinates and color bytes scaled by one half. */
#define SET_COORDINATES(vertex, texture)                             \
    (vertex)->u = (float)((texture) & 0xFFFF);                       \
    (vertex)->v = (float)(((texture) >> 16) & 0xFFFF)

#define SET_COLOR(vertex, color)                                     \
    (vertex)->r = (float)((color) & 0xFF) * 0.5f;                    \
    (vertex)->g = (float)(((color) & 0xFF00) >> 8) * 0.5f;           \
    (vertex)->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f;        \
    (vertex)->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(vertex, px, py, pz)                             \
    (vertex)->x = (float)(px);                                       \
    (vertex)->y = (float)(py);                                       \
    (vertex)->z = (float)(pz);                                       \
    (vertex)->w = 1.0f

int func_123550(Vertex *out, int capacity, Batch *head, Settings *settings)
{
    View *view = settings->view;
    unsigned int corner = settings->width | (settings->height << 16);
    int room = capacity / 2;
    float center_x = view->center_x, center_y = view->center_y, center_z = view->center_z;
    float limit_x = view->limit_x, limit_y = view->limit_y;
    float scale_x = view->scale_x, scale_y = view->scale_y;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    Vertex *vertex = out;
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *particle = batch->particles + batch->first;
        Particle *last = particle + batch->count;

        do {
            Trail *trail = particle->trail;
            float time = particle->time;
            float fade = Min(trail->fade_rate * time, 1.0f);
            float scale = fade * trail->size;
            int count = trail->count;
            float size, size_rate, red_rate, green_rate, blue_rate, red, green, blue;
            float phase, whole, step, start, alpha, now, now_alpha, next, next_alpha;
            float origin_x, origin_y, origin_z, velocity_x, velocity_y, velocity_z;

            if (room < count) {
                last = particle;
                break;
            }
            room -= count;
            step = trail->spacing;
            start = particle->start;
            phase = time * trail->density;
            red_rate = trail->red_rate * trail->aging;
            blue_rate = trail->blue_rate * trail->aging;
            green_rate = trail->green_rate * trail->aging;
            size = scale * (1.0f + time * trail->aging);
            size_rate = scale * trail->aging;
            red = trail->red + red_rate * time;
            green = trail->green + green_rate * time;
            blue = trail->blue + blue_rate * time;
            whole = floorf(phase) + 1.0f;
            velocity_x = particle->velocity.x;
            velocity_y = particle->velocity.y;
            velocity_z = particle->velocity.z;
            origin_x = particle->origin.x;
            origin_y = particle->origin.y;
            origin_z = particle->origin.z;
            alpha = fade * 255.9f;
            now = time;
            now_alpha = alpha;
            next = whole * step;
            next_alpha = (whole - phase) * alpha;
            for (;;) {
                if (!(now < start)) {
                    unsigned int color;
                    float x, y, z, width, radius, clip_x, clip_y, clip_z, clip_w, inverse, half_width, half_height;
                    float screen_x, screen_y, distance_x, distance_y;
                    int x0, y0, x1, y1, depth;

                    if (now > 1.0f)
                        break;
                    x = origin_x + velocity_x * now;
                    y = origin_y + velocity_y * now;
                    z = origin_z + velocity_z * now;
                    width = size - size_rate * now;
                    color = PackColor((int)(red - red_rate * now), (int)(green - green_rate * now), (int)(blue - blue_rate * now), (int)now_alpha);
                    do {
                        clip_x = x * m00 + y * m10 + z * m20 + m30;
                        clip_y = x * m01 + y * m11 + z * m21 + m31;
                        clip_z = x * m02 + y * m12 + z * m22 + m32;
                        clip_w = x * m03 + y * m13 + z * m23 + m33;
                        if (clip_w < width)
                            goto skip;
                        inverse = 1.0f / clip_w;
                        radius = width * inverse;
                        screen_y = clip_y * inverse;
                        half_height = scale_y * radius;
                        half_width = scale_x * radius;
                        screen_x = clip_x * inverse;
                        x0 = center_x + screen_x - half_width;
                        distance_x = __builtin_fabsf(screen_x) - half_width;
                        y0 = center_y + screen_y - half_height;
                        depth = center_z + clip_z * inverse;
                        x1 = center_x + screen_x + half_width;
                        distance_y = __builtin_fabsf(screen_y) - half_height;
                        y1 = center_y + screen_y + half_height;
                        if (limit_x < distance_x || limit_y < distance_y)
                            goto skip;
                    } while (0);
                    do {
                        SET_COORDINATES(vertex, 0);
                        SET_POSITION(vertex, x0, y0, depth);
                        SET_COLOR(vertex, color);
                    } while (0);
                    do {
                        Vertex *second = vertex + 1;

                        SET_COORDINATES(second, corner);
                        second->q = 1.0f;
                        SET_COLOR(second, color);
                        SET_POSITION(second, x1, y1, depth);
                    } while (0);
                    vertex += 2;
                }
            skip:
                if (--count == 0)
                    break;
                now = next;
                now_alpha = next_alpha;
                next_alpha = alpha;
                next = now + step;
            }
            particle++;
        } while (particle != last);
        batch->count = last - (batch->particles + batch->first);
    }
    return vertex - out;
}
