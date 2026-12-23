/* RAC5 role
 * Symbol: func_1D5088
 * Name: TessellateTurnedSprites
 * Kind: descriptive
 * Subsystem: Particles / Tessellation
 * Confidence: high
 * Behavior: Expands the live particles of every emitter of a ring into six
 *   strip vertices each. A particle whose delay has run out fades: its alpha
 *   is scaled by its remaining life times a fade rate. The position is
 *   projected with the view matrix, the square is turned by the angle of the
 *   particle, and squares behind the viewer or outside the clip limits are
 *   skipped. The count and first index of each emitter are rewritten and the
 *   number of vertices written is returned.
 * Evidence: LEVEL_01:0x1D44B0 registers this function as the tessellation
 *   callback of a particle system with a record size of 0x3C bytes, the same
 *   as Particle here. The view record with its matrix, center, limits and
 *   scales is the one the other tessellation callbacks read. The purpose of
 *   the padding fields of the particle is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1D5088, LEVEL_02.REL + 0x1E9D20,
 *   LEVEL_03.REL + 0x1E7088 and 13 more placements of this source; 16 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1D5088 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    char pad_0C[0x10];
    float angle;
    char pad_20[0x4];
    float size;
    char pad_28[0x4];
    float delay;
    float life;
    float fade_rate;
    unsigned int color;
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

extern float cosf(float angle);
extern float sinf(float angle);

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

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

int func_1D5088(Vertex *start, int max, Emitter *head, RenderParams *params)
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
            unsigned int color = p->color;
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

            if (p->delay <= 0.0f) {
                unsigned int alpha = (int)Lerp(0.0f, (float)((p->color >> 24) & 0xFF), p->life * p->fade_rate);

                color = (p->color & 0xFFFFFF) | alpha << 24;
            }

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
                float tx = p->pos.x * m00 + p->pos.y * m10 + p->pos.z * m20 + m30;
                float ty = p->pos.x * m01 + p->pos.y * m11 + p->pos.z * m21 + m31;
                float tz = p->pos.x * m02 + p->pos.y * m12 + p->pos.z * m22 + m32;
                float tw = p->pos.x * m03 + p->pos.y * m13 + p->pos.z * m23 + m33;
                float ax;
                float bx;
                float ay;
                float by;
                float cx;
                float cy;
                float cz;

                if (tw < p->size) {
                    goto next;
                }
                inv = 1.0f / tw;
                px = tx * inv;
                py = ty * inv;
                pz = tz * inv;
                cx = center_x + px;
                cy = center_y + py;
                cz = center_z + pz;
                ax = cosf(p->angle) * (scale_x * (p->size * inv));
                ay = sinf(p->angle) * (scale_y * (p->size * inv));
                bx = sinf(p->angle) * (scale_x * (p->size * inv));
                by = cosf(p->angle) * (scale_y * (p->size * inv));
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
                depth = (int)cz;
                if (over_x > clip_x) {
                    goto next;
                }
                if (over_y > clip_y) {
                    goto next;
                }
            } while (0);

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 37 of 795 words differ */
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
