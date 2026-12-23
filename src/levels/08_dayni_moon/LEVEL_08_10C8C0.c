/* RAC5 role
 * Symbol: func_10C8C0
 * Name: PartDrawVelocityStreaks
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: medium
 * Behavior: Draw callback of a particle group. For every particle it
 *   projects the center to the screen, turns a rectangle of the given width
 *   and length along the direction of the velocity seen by the camera (or
 *   leaves it upright when the velocity is almost zero), scales the red, green
 *   and blue parts of its color with the remaining time, and writes six
 *   vertices of a textured strip. Particles closer than their own size or
 *   outside the screen limits are skipped. It returns the number of vertices
 *   written.
 * Evidence: LEVEL_04_109210 registers the address with record size 52
 *   through LEVEL_04:0x099A40. The matrix, center, limit and scale fields are
 *   the same as in the other draw callbacks of the group list; the vertices
 *   carry texture coordinates, a color and a position. func_233E00 turns a
 *   float into an unsigned integer.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x10C8C0; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x10C8C0 */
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
    float time;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float length;
    char pad_28[4];
    float width;
    char pad_30[4];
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
extern float sqrtf(float x);
extern unsigned int func_233E00(float value);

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

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ unsigned int Pack(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

int func_10C8C0(Vertex *vertices, int max_vertices, Group *list, DrawInfo *info)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + max_vertices;
    unsigned int uv1 = info->height << 16;
    unsigned int uv2 = info->width;
    unsigned int uv3 = info->width | (info->height << 16);
    RenderContext *context = info->context;
    float least = 0.0f;
    float right_x, right_y, right_z;
    float up_x, up_y, up_z;
    float center_x, center_y, center_z;
    float limit_x, limit_y;
    float scale_x, scale_y;
    float xx, xy, xz, xw;
    float yx, yy, yz, yw;
    float zx, zy, zz, zw;
    float tx, ty, tz, tw;
    Group *group;

    right_x = context->camera.x.x;
    right_y = context->camera.x.y;
    right_z = context->camera.x.z;
    up_x = context->camera.y.x;
    up_y = context->camera.y.y;
    up_z = context->camera.y.z;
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
            float fade = Max(p->time, least);
            float cx = p->position.x;
            float cy = p->position.y;
            float cz = p->position.z;
            float vx = p->velocity.x;
            float vy = p->velocity.y;
            float vz = p->velocity.z;
            float length = p->length;
            float width = p->width;
            float square = vx * vx + vy * vy + vz * vz;
            float cosine, sine;
            float x, y, z, w;
            float k, px, py, pz, wide, tall, lx, ly, wx, wy, ax, ay, bx, by, sx, sy, sz;
            float reach_x, reach_y;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int tint;
            unsigned int color;

            if (square < 1.0000001e-06f) {
                cosine = 1.0f;
                sine = 0.0f;
            } else {
                float inverse = -1.0f / Sqrt(square);

                cosine = inverse * (vx * right_x + vy * right_y + vz * right_z);
                sine = inverse * (vx * up_x + vy * up_y + vz * up_z);
            }
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 182 of 919 words differ */
                x = cx * xx + cy * yx + cz * zx + tx;
                y = cx * xy + cy * yy + cz * zy + ty;
                z = cx * xz + cy * yz + cz * zz + tz;
                w = cx * xw + cy * yw + cz * zw + tw;
                if (w < (length < width ? width : length))
                    goto next;
                k = 1.0f / w;
                px = x * k;
                py = y * k;
                wide = width * k;
                tall = length * k;
                wx = scale_x * wide;
                pz = z * k;
                lx = scale_x * tall;
                wy = scale_y * wide;
                ax = cosine * wx;
                sx = center_x + px;
                sy = center_y + py;
                sz = center_z + pz;
                ly = scale_y * tall;
                ay = sine * wy;
                bx = sine * lx;
                by = cosine * ly;
                reach_y = fabsf(py) - fabsf(ay) - fabsf(by);
                x0 = sx - ax - bx;
                y0 = sy - ay + by;
                x1 = sx - ax + bx;
                y1 = sy - ay - by;
                reach_x = fabsf(px) - fabsf(ax) - fabsf(bx);
                x2 = sx + ax - bx;
                y2 = sy + ay + by;
                x3 = sx + ax + bx;
                y3 = sy + ay - by;
                depth = sz;
                if (reach_x > limit_x)
                    goto next;
                if (reach_y > limit_y)
                    goto next;
            } while (0);
            tint = p->color;
            color = Pack(func_233E00((float)(tint & 0xFF) * fade), func_233E00((float)((tint >> 8) & 0xFF) * fade),
                         func_233E00((float)((tint >> 16) & 0xFF) * fade), tint >> 24);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes shorter */
                Vertex *v = out;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 35 of 919 words differ */
                    SetFirstClearVertex(v, x0, y0, depth);
                } while (0);

                SetFirstVertex(v + 1, color, x0, y0, depth);

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                    SetVertex(v + 2, uv1, color, x1, y1, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes shorter */
                    SetVertex(v + 3, uv2, color, x2, y2, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 109 of 919 words differ */
                    SetVertex(v + 4, uv3, color, x3, y3, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 29 of 919 words differ */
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
