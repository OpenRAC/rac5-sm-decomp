/* RAC5 role
 * Symbol: func_1CD8A8
 * Name: BuildRibbonStrip
 * Kind: descriptive
 * Subsystem: Graphics / Ribbons
 * Confidence: high
 * Behavior: Vertex callback of a ribbon between two points. It trims the
 *   ring of joints with func_0F1F60, places every joint on the line at its
 *   stored fraction and writes two vertices at the ribbon's width to both
 *   sides, turned towards the camera. The strip starts and ends with a
 *   degenerate vertex, the texture coordinate grows by 0.75 per joint, and the
 *   number of written vertices is returned, or 0 when no joint is left or
 *   fewer than four vertices fit.
 * Evidence: LEVEL_01:0x1AFBB8 registers this function as the callback of a
 *   sprite type with records of 0x14 bytes, and LEVEL_01:0x1AF358 fills the
 *   same group with evenly spaced fractions. LEVEL_01:0x1083D0 is the same
 *   builder with a texture step taken from the record.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1CD8A8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1CD8A8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 side;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad00[4];
    float fraction;
    char pad08[0xC];
} Particle;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Node;

typedef struct {
    Node ring;
    char pad10[4];
    Vec3 *from;
    Vec3 *to;
    float width;
    float u;
    unsigned int color;
} Ribbon;

typedef struct {
    char pad00[0x70];
    Vec3 eye;
} Camera;

typedef struct {
    Camera *camera;
} View;

extern Vec3 D_0022CE08;

extern int func_0F1F60(void **output, Node *head, int stride, int float_offset);
extern float sqrtf(float x);

static __inline__ void Vec3_Sub(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ void Vec3_Copy(Vec3 *r, Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Vec3_Cross(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Vec3_Lerp(Vec3 *r, Vec3 *a, Vec3 *b, float t)
{
    r->x = (b->x - a->x) * t + a->x;
    r->y = (b->y - a->y) * t + a->y;
    r->z = (b->z - a->z) * t + a->z;
}

static __inline__ float Normalize(Vec3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-7f)
        return 0.0f;
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

#define SET_VERTEX(vertex, tu, tv, red, green, blue, alpha, px, py, pz) \
    do { \
        Vertex *dst = (vertex); \
 \
        dst->u = (tu); \
        dst->v = (tv); \
        dst->q = 1.0f; \
        dst->r = (red); \
        dst->g = (green); \
        dst->b = (blue); \
        dst->a = (alpha); \
        dst->x = (px); \
        dst->y = (py); \
        dst->z = (pz); \
        dst->w = 1.0f; \
    } while (0)

#define RED(color) ((float)((color) & 0xFF) * 0.5f)
#define GREEN(color) ((float)(((color) & 0xFF00) >> 8) * 0.5f)
#define BLUE(color) ((float)(((color) & 0xFF0000) >> 16) * 0.5f)
#define ALPHA(color) ((float)(((color) & 0xFF000000) >> 24) * 0.5f)

int func_1CD8A8(Vertex *vertices, int capacity, Ribbon *ribbon, View *view)
{
    void *found[2];
    Basis basis;
    Vec3 point;
    Vertex *limit;
    Vertex *out;
    Node *node;
    Particle *particle;
    unsigned int color;
    float u;
    float lastX, lastY, lastZ;

    if (!func_0F1F60(found, &ribbon->ring, sizeof(Particle), 0))
        return 0;
    node = found[0];
    particle = found[1];
    limit = &vertices[capacity - 1];
    if (capacity < 4)
        return 0;

    color = ribbon->color;
    Vec3_Sub(&basis.forward, ribbon->to, ribbon->from);
    Normalize(&basis.forward);
    Vec3_Copy(&basis.up, &D_0022CE08);
    Vec3_Cross(&basis.side, &basis.up, &basis.forward);

    SET_VERTEX(vertices, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, ribbon->from->x, ribbon->from->y, ribbon->from->z);
    out = vertices + 1;
    lastX = 0.0f;
    lastY = 0.0f;
    lastZ = 0.0f;
    u = ribbon->u;

    for (;;) {
        int available = (limit - out) / 2;
        int count = node->count;
        Particle *end;

        if (count > available)
            count = available;
        end = particle + count;
        while (particle != end) {
            float x, y, z;
            float width, dx, dy, dz;
            float offX, offY, offZ;
            float nearX, nearY, nearZ;
            float length2;

            Vec3_Lerp(&point, ribbon->from, ribbon->to, particle->fraction);
            x = point.x;
            y = point.y;
            z = point.z;
            width = ribbon->width;
            dx = x - view->camera->eye.x;
            dy = y - view->camera->eye.y;
            dz = z - view->camera->eye.z;
            offZ = dx * basis.forward.y - dy * basis.forward.x;
            offX = dy * basis.forward.z - dz * basis.forward.y;
            offY = dz * basis.forward.x - dx * basis.forward.z;
            length2 = offX * offX + offY * offY + offZ * offZ;
            if (length2 > 0.0000010000001f)
                width /= sqrtf(length2);
            nearX = x + offX * width;
            nearY = y + offY * width;
            nearZ = z + offZ * width;
            lastX = x - offX * width;
            lastY = y - offY * width;
            lastZ = z - offZ * width;
            SET_VERTEX(&out[0], u, 0.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), nearX, nearY, nearZ);
            SET_VERTEX(&out[1], u, 1.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), lastX, lastY, lastZ);
            out += 2;
            u += 0.75f;
            particle++;
        }
        node = node->next;
        if (node == &ribbon->ring)
            break;
        particle = node->particles + node->first;
    }

    SET_VERTEX(out, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, lastX, lastY, lastZ);
    out++;
    return out - vertices;
}
