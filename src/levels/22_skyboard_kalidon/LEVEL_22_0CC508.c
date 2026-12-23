/* RAC5 role
 * Symbol: func_0CC508
 * Name: BuildRotatedSpriteStrips
 * Kind: descriptive
 * Subsystem: Particles / Vertex build
 * Confidence: high
 * Behavior: Walks a ring of particle emitters and writes six 48 byte
 *   vertices per visible particle to the output buffer. The remaining life
 *   blends the size and the four color bytes, the position is transformed and
 *   divided by its depth, and the rotated sprite is dropped when it lies in
 *   front of the near limit or outside the clip limits. The first and last
 *   vertex repeat a corner with a zero color, and the particle count of an
 *   emitter is reduced when the buffer has no room. Returns the number of
 *   vertices written.
 * Evidence: The particle record of 84 bytes and the ring node match the
 *   routine at 0xE0788 just before it, which steps the same life, size and
 *   rotation fields. The view block at offset 0 of the last argument supplies
 *   a 4 by 4 matrix, a screen center, clip limits and scales at 0xC0 to 0xD8.
 *   func_14A630 converts a float to an unsigned integer. The name of the
 *   effect that uses it is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0CC508; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0CC508 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float life;
    float step;
    Vec3 pos;
    Vec3 velocity;
    char pad_20[0x4];
    float size;
    float size_range;
    float axis_x;
    float axis_y;
    char pad_34[0xC];
    float color_range[4];
    unsigned char color[4];
} Particle;

typedef struct Emitter {
    struct Emitter *prev;
    struct Emitter *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Emitter;

typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    float m[16];
    char pad_40[0x80];
    float center_x;
    float center_y;
    float center_z;
    float clip_x;
    float clip_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    View *view;
    unsigned short u;
    unsigned short v;
} RenderParams;

extern unsigned int func_14A630(float value) __attribute__((const));

static __inline__ unsigned int ColorAt(unsigned int base, float range, float t)
{
    return base + func_14A630(range * t);
}

#define SET_VERTEX(VERTEX, UV, COLOR, X, Y, Z)                           \
    do {                                                                 \
        vertex = VERTEX;                                                 \
        vertex->s = (float)((UV) & 0xFFFF);                              \
        vertex->t = (float)(((UV) >> 16) & 0xFFFF);                      \
        vertex->q = 1.0f;                                                \
        vertex->r = (float)((COLOR) & 0xFF) * 0.5f;                      \
        vertex->g = (float)(((COLOR) & 0xFF00) >> 8) * 0.5f;             \
        vertex->b = (float)(((COLOR) & 0xFF0000) >> 16) * 0.5f;          \
        vertex->a = (float)(((COLOR) & 0xFF000000) >> 24) * 0.5f;        \
        vertex->x = (float)(X);                                          \
        vertex->y = (float)(Y);                                          \
        vertex->z = (float)(Z);                                          \
        vertex->w = 1.0f;                                                \
    } while (0)

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float Max(float a, float b)
{
    return (a + b + Abs(a - b)) * 0.5f;
}

int func_0CC508(Vertex *start, int max, Emitter *head, RenderParams *params)
{
    Vertex *limit = start + max;
    View *view = params->view;
    unsigned int u = params->u;
    unsigned int v = params->v << 16;
    unsigned int uv = u | v;
    float center_x = view->center_x;
    float center_y = view->center_y;
    float center_z = view->center_z;
    float clip_x = view->clip_x;
    float clip_y = view->clip_y;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m00 = view->m[0];
    float m01 = view->m[1];
    float m02 = view->m[2];
    float m03 = view->m[3];
    float m10 = view->m[4];
    float m11 = view->m[5];
    float m12 = view->m[6];
    float m13 = view->m[7];
    float m20 = view->m[8];
    float m21 = view->m[9];
    float m22 = view->m[10];
    float m23 = view->m[11];
    float m30 = view->m[12];
    float m31 = view->m[13];
    float m32 = view->m[14];
    float m33 = view->m[15];
    Vertex *out = start;
    Emitter *e;

    for (e = head->next; e != head; e = e->next) {
        Particle *first;
        Particle *end;
        Particle *p;
        int room = limit - out;

        if (room < e->count * 6) {
            e->count = room / 6;
            if (e->count == 0) {
                continue;
            }
        }
        first = e->particles + e->first;
        end = first + e->count;
        p = first;
        do {
            float life = Max(0.0f, p->life);
            float x = p->pos.x;
            float y = p->pos.y;
            float z = p->pos.z;
            unsigned int c0 = ColorAt(p->color[0], p->color_range[0], life);
            unsigned int c1 = ColorAt(p->color[1], p->color_range[1], life);
            unsigned int c2 = ColorAt(p->color[2], p->color_range[2], life);
            unsigned int c3 = ColorAt(p->color[3], p->color_range[3], life);
            unsigned int color = (c0 << 24) | (c1 << 16) | (c2 << 8) | c3;
            float size = p->size + life * p->size_range;
            float inv;
            float px;
            float py;
            float pz;
            float over_x;
            float over_y;
            int x0;
            int y0;
            int x1;
            int y1;
            int x2;
            int y2;
            int x3;
            int y3;
            int depth;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                float tx = x * m00 + y * m10 + z * m20 + m30;
                float ty = x * m01 + y * m11 + z * m21 + m31;
                float tz = x * m02 + y * m12 + z * m22 + m32;
                float tw = x * m03 + y * m13 + z * m23 + m33;
                float scale;
                float sx;
                float sy;
                float ax;
                float bx;
                float ay;
                float by;
                float cx;
                float cy;

                if (tw < size) {
                    goto next;
                }
                inv = 1.0f / tw;
                px = tx * inv;
                py = ty * inv;
                pz = tz * inv;
                scale = size * inv;
                sx = scale_x * scale;
                sy = scale_y * scale;
                ax = p->axis_x * sx;
                bx = p->axis_y * sx;
                ay = p->axis_y * sy;
                by = p->axis_x * sy;
                cx = center_x + px;
                cy = center_y + py;
                over_x = Abs(px) - Abs(ax) - Abs(bx);
                over_y = Abs(py) - Abs(ay) - Abs(by);
                x0 = (int)(cx - ax - bx);
                y0 = (int)(cy - ay + by);
                x1 = (int)(cx - ax + bx);
                y1 = (int)(cy - ay - by);
                x2 = (int)(cx + ax - bx);
                y2 = (int)(cy + ay + by);
                x3 = (int)(cx + ax + bx);
                y3 = (int)(cy + ay - by);
                depth = (int)(center_z + pz);
                if (over_x > clip_x) {
                    goto next;
                }
                if (over_y > clip_y) {
                    goto next;
                }
            } while (0);

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                Vertex *vertex;

                SET_VERTEX(&out[0], 0, 0, x0, y0, depth);
                {
                    Vertex *vertex;

                    SET_VERTEX(&out[1], 0, color, x0, y0, depth);
                }
                SET_VERTEX(&out[2], v, color, x1, y1, depth);
                SET_VERTEX(&out[3], u, color, x2, y2, depth);
                SET_VERTEX(&out[4], uv, color, x3, y3, depth);
                SET_VERTEX(&out[5], uv, 0, x3, y3, depth);
                out += 6;
            } while (0);
        next:
            p++;
        } while (p != end);
        e->count = end - first;
        e->first = first - e->particles;
    }
    return out - start;
}
