/* RAC5 role
 * Symbol: func_10E318
 * Name: WritePathSpriteVertices
 * Kind: descriptive
 * Subsystem: Rendering / Particle sprites
 * Confidence: medium
 * Behavior: Walks the blocks of a sprite ring that belongs to one curved
 *   path. Each sprite position is a quadratic curve between a start and an end
 *   point through a bent middle point, plus a drift taken from the owner while
 *   its flag is set. Sprites in front of the camera and inside the screen are
 *   written as six strip vertices each, with an optional alpha that fades with
 *   the curve time; the function returns the number of vertices written.
 * Evidence: The curve weights are (1-t)^2, 2t(1-t) and t^2 over the start,
 *   middle and end vectors, and the middle point is the line point offset
 *   along a side vector by two settings values. The start, end, side and owner
 *   pointers are read from the record of the ring, and each visible sprite
 *   writes six vertices.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x10E318, LEVEL_02.REL + 0x114660,
 *   LEVEL_03.REL + 0x10BFE0 and 12 more placements of this source; 15 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x10E318 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u;
    float v;
    float q;
    int pad0C;
    float r, g, b, a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    float time;
    float radius;
    unsigned int color;
    float axis_y;
    float axis_x;
    float alpha;
    unsigned char fades;
} Sprite;

typedef struct {
    float unk00;
    float along;
    float aside;
} Settings;

typedef struct {
    char pad00[0x20];
    Vec3 motion;
    char pad2C[0x38];
    unsigned int flags;
} Owner;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Sprite *sprites;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    Block ring;
    int unk10;
    const Vec3 *start;
    const Vec3 *end;
    const Vec3 *side;
    Owner *owner;
    Vec3 motion;
    const Settings *settings;
} Path;

typedef struct {
    float matrix[16];
    char pad40[0x80];
    Vec3 center;
    float width;
    float height;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    View *view;
    unsigned short u;
    unsigned short v;
} Setup;

extern float fabsf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

static __inline__ void Copy(Vec3 *o, const Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static __inline__ void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *o, const Vec3 *a, const Vec3 *b, float k)
{
    o->x = a->x + b->x * k;
    o->y = a->y + b->y * k;
    o->z = a->z + b->z * k;
}

static __inline__ void Normalize(Vec3 *o, const Vec3 *a)
{
    float length = Sqrt(a->x * a->x + a->y * a->y + a->z * a->z);
    float k = 1.0f / length;

    o->x = k * a->x;
    o->y = k * a->y;
    o->z = k * a->z;
}

static __inline__ void Curve(Vec3 *o, const Vec3 *a, const Vec3 *b, const Vec3 *c, float t)
{
    float s = 1.0f - t;
    float ka = s * s;
    float kb = s * (t + t);
    float kc = t * t;

    o->x = a->x * ka + b->x * kb + c->x * kc;
    o->y = a->y * ka + b->y * kb + c->y * kc;
    o->z = a->z * ka + b->z * kb + c->z * kc;
}

static __inline__ float CurveValue(float a, float b, float c, float t)
{
    float s = 1.0f - t;

    return s * s * a + s * (t + t) * b + t * t * c;
}

static __inline__ int Mix(int a, int b, float t)
{
    return (int)((b - a) * t) + a;
}

#define SET_VERTEX(vertex, uv, color, px, py, pz)      \
    do {                                               \
        Vertex *out = (vertex);                        \
        out->u = (uv) & 0xFFFF;                        \
        out->v = ((uv) >> 16) & 0xFFFF;                \
        out->q = 1.0f;                                 \
        out->r = ((color) & 0xFF) * 0.5f;              \
        out->g = (((color) & 0xFF00) >> 8) * 0.5f;     \
        out->b = (((color) & 0xFF0000) >> 16) * 0.5f;  \
        out->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        out->x = (px);                                 \
        out->y = (py);                                 \
        out->z = (pz);                                 \
        out->w = 1.0f;                                 \
    } while (0)

int func_10E318(Vertex *out, int capacity, Path *path, Setup *setup)
{
    Vec3 delta;
    Vec3 direction;
    Vec3 middle;
    const Vec3 *start = path->start;
    const Vec3 *end_point = path->end;
    const Settings *settings = path->settings;
    const Vec3 *side = path->side;
    Owner *owner = path->owner;
    Vec3 *motion = &path->motion;
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    View *view;
    unsigned int uv_right, uv_bottom, uv_corner;
    float center_x, center_y, center_z;
    float width, height;
    float scale_x, scale_y;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    Block *block;

    Sub(&delta, end_point, start);
    Normalize(&direction, &delta);
    if (owner->flags & 1)
        Copy(motion, &owner->motion);
    view = setup->view;
    uv_right = PackUv(setup->u, 0);
    uv_bottom = PackUv(0, setup->v);
    uv_corner = PackUv(setup->u, setup->v);
    center_x = view->center.x;
    center_y = view->center.y;
    center_z = view->center.z;
    width = view->width;
    height = view->height;
    scale_x = view->scale_x;
    scale_y = view->scale_y;
    m00 = view->matrix[0];
    m01 = view->matrix[1];
    m02 = view->matrix[2];
    m03 = view->matrix[3];
    m10 = view->matrix[4];
    m11 = view->matrix[5];
    m12 = view->matrix[6];
    m13 = view->matrix[7];
    m20 = view->matrix[8];
    m21 = view->matrix[9];
    m22 = view->matrix[10];
    m23 = view->matrix[11];
    m30 = view->matrix[12];
    m31 = view->matrix[13];
    m32 = view->matrix[14];
    m33 = view->matrix[15];
    AddScaled(&middle, start, &delta, settings->along);
    AddScaled(&middle, &middle, side, settings->aside);
    for (block = path->ring.next; block != &path->ring; block = block->next) {
        int room = limit - vertex;
        Sprite *first;
        Sprite *sprite;
        Sprite *end;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = block->sprites + block->first;
        end = first + block->count;
        sprite = first;
        do {
            Vec3 point;
            float x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            Curve(&point, start, &middle, end_point, sprite->time);
            AddScaled(&point, &point, motion, CurveValue(0.0f, 1.0f, 0.5f, sprite->time));
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 184 of 867 words differ */
                float px = point.x * m00 + point.y * m10 + point.z * m20 + m30;
                float py = point.x * m01 + point.y * m11 + point.z * m21 + m31;
                float pz = point.x * m02 + point.y * m12 + point.z * m22 + m32;
                float w = point.x * m03 + point.y * m13 + point.z * m23 + m33;
                float radius = sprite->radius;
                float inverse;
                float size;
                float size_x, size_y;
                float right_x, right_y;
                float up_x, up_y;
                float edge_x, edge_y;
                float sx, sy, sz;
                float cx, cy, cz;

                if (w < radius) {
                    sprite++;
                    goto next;
                }
                inverse = 1.0f / w;
                sx = px * inverse;
                sy = py * inverse;
                sz = pz * inverse;
                size = radius * inverse;
                size_x = scale_x * size;
                size_y = scale_y * size;
                right_x = sprite->axis_x * size_x;
                up_x = sprite->axis_y * size_x;
                right_y = sprite->axis_y * size_y;
                up_y = sprite->axis_x * size_y;
                edge_x = fabsf(sx) - fabsf(right_x) - fabsf(up_x);
                edge_y = fabsf(sy) - fabsf(right_y) - fabsf(up_y);
                cx = center_x + sx;
                cy = center_y + sy;
                cz = center_z + sz;
                x0 = (int)(cx - right_x - up_x);
                y0 = (int)(cy - right_y + up_y);
                x1 = (int)(cx - right_x + up_x);
                y1 = (int)(cy - right_y - up_y);
                x2 = (int)(cx + right_x - up_x);
                y2 = (int)(cy + right_y + up_y);
                x3 = (int)(cx + right_x + up_x);
                y3 = (int)(cy + right_y - up_y);
                depth = (int)cz;
                if (width < edge_x)
                    goto skip;
                if (height < edge_y) {
                    sprite++;
                    goto next;
                }
            } while (0);
            color = sprite->color;
            if (sprite->fades)
                color = (color & 0xFFFFFF) | (Mix((int)(sprite->alpha * 255.0f), 0, sprite->time) << 24);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 62 of 867 words differ */
                Vertex *v = vertex;

                SET_VERTEX(v + 0, 0u, 0u, x0, y0, depth);
                SET_VERTEX(v + 1, 0u, color, x0, y0, depth);
                SET_VERTEX(v + 2, uv_bottom, color, x1, y1, depth);
                SET_VERTEX(v + 3, uv_right, color, x2, y2, depth);
                SET_VERTEX(v + 4, uv_corner, color, x3, y3, depth);
                SET_VERTEX(v + 5, uv_corner, 0u, x3, y3, depth);
            } while (0);
            vertex += 6;
        skip:
            sprite++;
        next:;
        } while (sprite != end);
        block->count = end - first;
        block->first = first - block->sprites;
    }
    return vertex - out;
}
