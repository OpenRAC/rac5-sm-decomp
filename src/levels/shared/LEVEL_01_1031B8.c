/* RAC5 role
 * Symbol: func_1031B8
 * Name: PartDrawDelayedCards
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: medium
 * Behavior: Draw callback of a particle group. Every particle whose age has
 *   passed its delay is projected to the screen and written as six vertices of
 *   a textured card turned by the stored angle; its size goes from the start
 *   size to the end size and its opacity falls with its age. Cards closer than
 *   their own size or outside the screen limits are skipped. It returns the
 *   number of vertices written.
 * Evidence: LEVEL_01_103DD0 registers the address with record size 72
 *   through LEVEL_01:0x096948, together with a second routine at 0x102F58. The
 *   group list, the matrix, the center, limit and scale fields and the vertex
 *   record are the same as in the other draw callbacks of this group list.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1031B8, LEVEL_02.REL + 0x109368,
 *   LEVEL_03.REL + 0x101A50 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1031B8 */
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
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 t;
} Matrix;

typedef struct {
    Matrix projection;
    Matrix camera;
    char pad_80[0x40];
    float center_x;
    float center_y;
    float center_z;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} RenderContext;

typedef struct {
    unsigned int color;
    Vec3 position;
    Vec3 velocity;
    float age;
    float rate;
    float angle;
    float start_size;
    float end_size;
    float drag;
    float spin;
    float gravity;
    float delay;
    int opacity;
    float lift;
} Particle;

typedef struct Group {
    struct Group *previous;
    struct Group *next;
    Particle *items;
    unsigned short first;
    unsigned short count;
} Group;

typedef struct {
    RenderContext *context;
    unsigned short width;
    unsigned short height;
} DrawInfo;

extern float fabsf(float x);
extern float cosf(float x);
extern float sinf(float x);

static __inline__ void SetTexture(Vertex *v, unsigned int uv)
{
    v->s = (float)(uv & 0xFFFF);
    v->t = (float)((uv >> 16) & 0xFFFF);
    v->q = 1.0f;
}

static __inline__ void ClearTexture(Vertex *v)
{
    v->s = 0.0f;
    v->t = 0.0f;
    v->q = 1.0f;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->r = (float)(color & 0xFF) * 0.5f;
    v->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void ClearColor(Vertex *v)
{
    v->r = 0.0f;
    v->g = 0.0f;
    v->b = 0.0f;
    v->a = 0.0f;
}

static __inline__ void SetPosition(Vertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static __inline__ void SetVertex(Vertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    SetTexture(v, uv);
    SetColor(v, color);
    SetPosition(v, x, y, z);
}

static __inline__ void SetClearVertex(Vertex *v, unsigned int uv, int x, int y, int z)
{
    SetTexture(v, uv);
    ClearColor(v);
    SetPosition(v, x, y, z);
}

static __inline__ void SetFirstVertex(Vertex *v, unsigned int color, int x, int y, int z)
{
    ClearTexture(v);
    SetColor(v, color);
    SetPosition(v, x, y, z);
}

static __inline__ void SetFirstClearVertex(Vertex *v, int x, int y, int z)
{
    ClearTexture(v);
    ClearColor(v);
    SetPosition(v, x, y, z);
}


int func_1031B8(Vertex *vertices, int max_vertices, Group *list, DrawInfo *info)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + max_vertices;
    unsigned int uv1 = info->height << 16;
    unsigned int uv2 = info->width;
    unsigned int uv3 = info->width | (info->height << 16);
    RenderContext *context = info->context;
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
    float xx, xy, xz, xw;
    float yx, yy, yz, yw;
    float zx, zy, zz, zw;
    float tx, ty, tz, tw;
    Group *group;

    center_x = context->center_x;
    center_y = context->center_y;
    center_z = context->center_z;
    limit_x = context->limit_x;
    limit_y = context->limit_y;
    scale_x = context->scale_x;
    scale_y = context->scale_y;
    xx = context->projection.x.x;
    xy = context->projection.x.y;
    xz = context->projection.x.z;
    xw = context->projection.x.w;
    yx = context->projection.y.x;
    yy = context->projection.y.y;
    yz = context->projection.y.z;
    yw = context->projection.y.w;
    zx = context->projection.z.x;
    zy = context->projection.z.y;
    zz = context->projection.z.z;
    zw = context->projection.z.w;
    tx = context->projection.t.x;
    ty = context->projection.t.y;
    tz = context->projection.t.z;
    tw = context->projection.t.w;
    for (group = list->next; group != list; group = group->next) {
        Particle *first;
        Particle *last;
        Particle *p;

        if (limit - out < group->count * 6) {
            group->count = (limit - out) / 6;
            if (group->count == 0)
                continue;
        }
        first = group->items + group->first;
        last = first + group->count;
        p = first;
        do {
            float age;
            float r;
            float cx;
            float cy;
            float cz;
            float x, y, z, w;
            float k, radius, px, py, pz, rx, ry, ax, ay, bx, by, sx, sy, sz;
            float reach_x, reach_y, left, right, top, bottom;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            age = p->age;
            if (age < p->delay)
                goto next;
            r = (p->end_size - p->start_size) * age + p->start_size;
            color = (p->color & 0xFFFFFF) | (((int)(-p->opacity * age) + p->opacity) << 24);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
                cx = p->position.x;
                cy = p->position.y;
                cz = p->position.z;
                x = cx * xx + cy * yx + cz * zx + tx;
                y = cx * xy + cy * yy + cz * zy + ty;
                z = cx * xz + cy * yz + cz * zz + tz;
                w = cx * xw + cy * yw + cz * zw + tw;
                if (w < r)
                    goto next;
                k = 1.0f / w;
                radius = r * k;
                px = x * k;
                py = y * k;
                pz = z * k;
                sx = center_x + px;
                sy = center_y + py;
                sz = center_z + pz;
                rx = scale_x * radius;
                ax = cosf(p->angle) * rx;
                ry = scale_y * radius;
                ay = sinf(p->angle) * ry;
                bx = sinf(p->angle) * rx;
                by = cosf(p->angle) * ry;
                reach_x = fabsf(px) - fabsf(ax) - fabsf(bx);
                reach_y = fabsf(py) - fabsf(ay) - fabsf(by);
                top = sy - ay;
                left = sx - ax;
                right = sx + ax;
                bottom = sy + ay;
                x0 = left - bx;
                y0 = top + by;
                x1 = left + bx;
                y1 = top - by;
                x2 = right - bx;
                y2 = bottom + by;
                x3 = right + bx;
                y3 = bottom - by;
                depth = sz;
                if (reach_x > limit_x)
                    goto next;
                if (reach_y > limit_y)
                    goto next;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 773 words differ */
                Vertex *v = out;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 17 of 773 words differ */
                    SetFirstClearVertex(v, x0, y0, depth);
                } while (0);

                SetFirstVertex(v + 1, color, x0, y0, depth);

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 104 of 773 words differ */
                    SetVertex(v + 2, uv1, color, x1, y1, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 19 of 773 words differ */
                    SetVertex(v + 3, uv2, color, x2, y2, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 111 of 773 words differ */
                    SetVertex(v + 4, uv3, color, x3, y3, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 30 of 773 words differ */
                    SetClearVertex(v + 5, uv3, x3, y3, depth);
                } while (0);
            } while (0);
            out += 6;
        next:
            p++;
        } while (p != last);
        group->count = last - first;
        group->first = first - group->items;
    }
    return out - vertices;
}
