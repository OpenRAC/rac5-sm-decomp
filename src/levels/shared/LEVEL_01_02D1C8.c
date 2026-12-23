/* RAC5 role
 * Symbol: func_02D1C8
 * Name: PartUpdateAndDrawKeyedCards
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: medium
 * Behavior: Update and draw callback of a particle group. It adds one to the
 *   time of every particle, replaces a finished particle by the last one of
 *   the group, and blends the color and the size between three keys (start,
 *   middle and end). Each remaining particle is projected to the screen and
 *   written as six vertices of a textured card turned by the stored axis;
 *   cards closer than their own size or outside the screen limits are skipped.
 *   The count of the group is updated and the number of vertices written is
 *   returned.
 * Evidence: LEVEL_01_02E208 registers the address with record size 56
 *   through LEVEL_01:0x096948. The group list, the matrix, the center, limit
 *   and scale fields and the vertex record are the same as in the other draw
 *   callbacks; the time is compared with two stored times that select the pair
 *   of colors and sizes.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x02D1C8, LEVEL_02.REL + 0x02D988,
 *   LEVEL_03.REL + 0x02CFB8 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x02D1C8 */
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
    float middle_time;
    float end_time;
    Vec3 position;
    unsigned int colors[3];
    float sizes[3];
    float axis_x;
    float axis_y;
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

static __inline__ unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float s = 1.0f - t;
    int red = (float)(from & 0xFF) * s + (float)(to & 0xFF) * t;
    int green = (float)((from >> 8) & 0xFF) * s + (float)((to >> 8) & 0xFF) * t;
    int blue = (float)((from >> 16) & 0xFF) * s + (float)((to >> 16) & 0xFF) * t;
    int alpha = (float)((from >> 24) & 0xFF) * s + (float)((to >> 24) & 0xFF) * t;

    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

int func_02D1C8(Vertex *vertices, int max_vertices, Group *list, DrawInfo *info)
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
        Particle *p;
        Particle *last;

        if (limit - out < group->count * 6) {
            group->count = (limit - out) / 6;
            if (group->count == 0)
                continue;
        }
        p = group->items + group->first;
        last = p + group->count;
        do {
            float size;
            float cx, cy, cz, axis_x, axis_y;
            float x, y, z, w;
            float k, px, py, pz, radius, rx, ry, ax, ay, bx, by, sx, sy, sz;
            float reach_x, reach_y;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            p->time += 1.0f;
            if (p->time >= p->end_time) {
                last--;
                *p = *last;
                continue;
            }
            if (p->time >= p->middle_time) {
                float t = (p->time - p->middle_time) / (p->end_time - p->middle_time);

                color = BlendColor(p->colors[1], p->colors[2], t);
                size = Lerp(p->sizes[1], p->sizes[2], t);
            } else {
                float t = p->time / p->middle_time;

                color = BlendColor(p->colors[0], p->colors[1], t);
                size = Lerp(p->sizes[0], p->sizes[1], t);
            }
            cx = p->position.x;
            cy = p->position.y;
            cz = p->position.z;
            axis_x = p->axis_x;
            axis_y = p->axis_y;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                x = cx * xx + cy * yx + cz * zx + tx;
                y = cx * xy + cy * yy + cz * zy + ty;
                z = cx * xz + cy * yz + cz * zz + tz;
                w = cx * xw + cy * yw + cz * zw + tw;
                if (w < size)
                    goto next;
                k = 1.0f / w;
                py = y * k;
                pz = z * k;
                radius = size * k;
                px = x * k;
                rx = scale_x * radius;
                sx = center_x + px;
                ry = scale_y * radius;
                sy = center_y + py;
                ax = axis_x * rx;
                ay = axis_y * ry;
                bx = axis_y * rx;
                by = axis_x * ry;
                reach_y = fabsf(py) - fabsf(ay) - fabsf(by);
                x0 = sx - ax - bx;
                y0 = sy - ay + by;
                x1 = sx - ax + bx;
                y1 = sy - ay - by;
                x2 = sx + ax - bx;
                reach_x = fabsf(px) - fabsf(ax) - fabsf(bx);
                sz = center_z + pz;
                y2 = sy + ay + by;
                x3 = sx + ax + bx;
                y3 = sy + ay - by;
                depth = sz;
                if (reach_x > limit_x)
                    goto next;
                if (reach_y > limit_y)
                    goto next;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 33 of 1039 words differ */
                Vertex *v = out;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 17 of 1039 words differ */
                    SetFirstClearVertex(v, x0, y0, depth);
                } while (0);

                SetFirstVertex(v + 1, color, x0, y0, depth);

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                    SetVertex(v + 2, uv1, color, x1, y1, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                    SetVertex(v + 3, uv2, color, x2, y2, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 111 of 1039 words differ */
                    SetVertex(v + 4, uv3, color, x3, y3, depth);
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 30 of 1039 words differ */
                    SetClearVertex(v + 5, uv3, x3, y3, depth);
                } while (0);
            } while (0);
            out += 6;
        next:
            p++;
        } while (p != last);
        group->count = last - (group->items + group->first);
    }
    return out - vertices;
}
