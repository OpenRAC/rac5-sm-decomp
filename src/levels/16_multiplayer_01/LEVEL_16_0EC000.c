/* RAC5 role
 * Symbol: func_0EC000
 * Name: BuildBeamStrip
 * Kind: descriptive
 * Subsystem: Effects / Beams
 * Confidence: high
 * Behavior: Fills a triangle strip for a beam between two points. It takes
 *   the particles that are left in the ring, writes one transparent vertex at
 *   the start point, a pair of vertices at both sides of every particle and
 *   one transparent vertex at the last position. The side offset is
 *   perpendicular to the beam and to the direction from the camera, and the
 *   texture coordinate grows by a fixed step per pair. Returns the number of
 *   vertices, or 0 without a particle or with room for less than four
 *   vertices.
 * Evidence: func_0D9400 returns the first live particle of the ring with the
 *   stride of 0x14 bytes, the path record at 0x14 has the layout that
 *   LEVEL_01:0x108B78 fills in, and the color word is split into four float
 *   channels scaled by one half. The camera position at 0x70 of the view
 *   record is inferred from its use.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0EC000; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0EC000 */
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
    Vec3 *from;
    Vec3 *to;
    float width;
    float u;
    float uStep;
    float uSpeed;
    unsigned int color;
} Path;

typedef struct {
    Node ring;
    char pad10[4];
    Path path;
} Beam;

typedef struct {
    char pad00[0x70];
    Vec3 eye;
} Camera;

typedef struct {
    Camera *camera;
} View;

extern Vec3 D_001CCD48;

extern int func_0D9400(void **output, Node *head, int stride, int float_offset);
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

int func_0EC000(Vertex *vertices, int capacity, Beam *beam, View *view)
{
    void *found[2];
    Basis basis;
    Vec3 point;
    Path *path;
    Vertex *limit;
    Vertex *out;
    Node *node;
    Particle *particle;
    unsigned int color;
    float u;
    float lastX, lastY, lastZ;

    if (!func_0D9400(found, &beam->ring, sizeof(Particle), 0))
        return 0;
    path = &beam->path;
    node = found[0];
    particle = found[1];
    limit = &vertices[capacity - 1];
    if (capacity < 4)
        return 0;

    color = path->color;
    Vec3_Sub(&basis.forward, path->to, path->from);
    Normalize(&basis.forward);
    Vec3_Copy(&basis.up, &D_001CCD48);
    Vec3_Cross(&basis.side, &basis.up, &basis.forward);

    SET_VERTEX(vertices, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, path->from->x, path->from->y, path->from->z);
    out = vertices + 1;
    lastX = 0.0f;
    lastY = 0.0f;
    lastZ = 0.0f;
    u = path->u;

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

            Vec3_Lerp(&point, path->from, path->to, particle->fraction);
            x = point.x;
            y = point.y;
            z = point.z;
            width = path->width;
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
            u += path->uStep;
            particle++;
        }
        node = node->next;
        if (node == &beam->ring)
            break;
        particle = node->particles + node->first;
    }

    SET_VERTEX(out, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, lastX, lastY, lastZ);
    out++;
    return out - vertices;
}
