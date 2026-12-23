/* RAC5 role
 * Symbol: func_1C5408
 * Name: BuildWavingBeamStrip
 * Kind: descriptive
 * Subsystem: Graphics / Beams
 * Confidence: high
 * Behavior: Vertex callback of a waving beam between two points. It trims
 *   the ring of steps, places every step on the line at its stored fraction,
 *   bends it with func_1C5CB0 when the beam has a motion record, and writes
 *   two vertices at the beam's width to both sides, turned towards the camera.
 *   Between two degenerate end vertices this forms one strip. At the end it
 *   draws a glow of 2.2 times the width in the middle of the last pair, stores
 *   that point as the end of the beam and returns the number of vertices.
 * Evidence: LEVEL_01:0x1D5D98 registers this function as the callback of a
 *   sprite type, and LEVEL_01:0x1D5DC0 fills the same record with the two
 *   points, width, color, texture and motion. func_0E7EF0 trims the ring and
 *   func_0989B0 draws a sprite for the view selected in D_001E57F4. Which
 *   weapon or gadget uses the beam is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C5408; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1C5408 */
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
    float phase;
    float scale;
    float limit;
    float threshold;
} Motion;

typedef struct {
    char pad00[0x14];
    const Vec3 *from;
    const Vec3 *to;
    void *target;
    Vec3 *direction;
    Vec3 end;
    float width;
    int pad34;
    unsigned int color;
    Motion *motion;
    unsigned int texture;
} Settings;

typedef struct {
    Node ring;
    char pad10[4];
    Settings settings;
} Beam;

typedef struct {
    char pad00[0x70];
    Vec3 eye;
} Camera;

typedef struct {
    Camera *camera;
} View;

extern int D_001DE798;
extern struct {
    unsigned int bits;
} D_001E57F4;
extern Vec3 D_00206D88;

extern int func_0E7EF0(void **output, Node *head, int stride, int float_offset);
extern void func_0989B0(Vec3 *position, unsigned int texture, unsigned int color, int depth, float width, float height);
extern void func_1C5CB0(Vec3 *position, Vec3 *direction, Vec3 *axes, Motion *motion, float dt);
extern float sqrtf(float x);

static __inline__ void Vec3_Sub(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ void Vec3_Copy(Vec3 *r, const Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Vec3_Cross(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Vec3_Lerp(Vec3 *r, const Vec3 *a, const Vec3 *b, float t)
{
    r->x = (b->x - a->x) * t + a->x;
    r->y = (b->y - a->y) * t + a->y;
    r->z = (b->z - a->z) * t + a->z;
}

static __inline__ void Vec3_Set(Vec3 *r, float x, float y, float z)
{
    r->x = x;
    r->y = y;
    r->z = z;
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

int func_1C5408(Vertex *vertices, int capacity, Beam *beam, View *view)
{
    void *found[2];
    Basis basis;
    Vec3 previous;
    Vec3 point;
    Basis segment;
    Settings *settings;
    Vertex *limit;
    Vertex *out;
    Node *node;
    Particle *particle;
    unsigned int color;
    float u;
    float nearX, nearY, nearZ;
    float farX, farY, farZ;

    if (!func_0E7EF0(found, &beam->ring, sizeof(Particle), 0))
        return 0;
    settings = &beam->settings;
    node = found[0];
    particle = found[1];
    limit = &vertices[capacity - 1];
    if (capacity < 4)
        return 0;

    color = settings->color;
    Vec3_Sub(&basis.forward, settings->to, settings->from);
    Normalize(&basis.forward);
    Vec3_Copy(&basis.up, &D_00206D88);
    Vec3_Cross(&basis.side, &basis.up, &basis.forward);
    u = settings->motion ? settings->motion->phase : 0.0f;

    SET_VERTEX(vertices, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, settings->from->x, settings->from->y, settings->from->z);
    out = vertices + 1;
    nearX = 0.0f;
    nearY = 0.0f;
    nearZ = 0.0f;
    farX = 0.0f;
    farY = 0.0f;
    farZ = 0.0f;
    Vec3_Copy(&previous, settings->from);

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
            float length2;
            float forwardX, forwardY, forwardZ;

            Vec3_Lerp(&point, settings->from, settings->to, particle->fraction);
            if (settings->motion)
                func_1C5CB0(&point, settings->direction, &basis.side, settings->motion, particle->fraction);
            Vec3_Sub(&segment.forward, &point, &previous);
            Normalize(&segment.forward);
            x = point.x;
            y = point.y;
            z = point.z;
            Vec3_Copy(&previous, &point);
            width = settings->width;
            dx = x - view->camera->eye.x;
            dy = y - view->camera->eye.y;
            dz = z - view->camera->eye.z;
            forwardX = segment.forward.x;
            forwardY = segment.forward.y;
            forwardZ = segment.forward.z;
            offZ = dx * forwardY - dy * forwardX;
            offX = dy * forwardZ - dz * forwardY;
            offY = dz * forwardX - dx * forwardZ;
            length2 = offX * offX + offY * offY + offZ * offZ;
            if (length2 > 0.0000010000001f)
                width /= sqrtf(length2);
            nearX = x + offX * width;
            nearY = y + offY * width;
            nearZ = z + offZ * width;
            farX = x - offX * width;
            farY = y - offY * width;
            farZ = z - offZ * width;
            SET_VERTEX(&out[0], u, 0.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), nearX, nearY, nearZ);
            SET_VERTEX(&out[1], u, 1.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), farX, farY, farZ);
            out += 2;
            particle++;
        }
        node = node->next;
        if (node == &beam->ring)
            break;
        particle = node->particles + node->first;
    }

    SET_VERTEX(out, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, farX, farY, farZ);
    out++;
    D_001E57F4.bits = 1 << D_001DE798;
    point.x = (farX - nearX) * 0.5f + nearX;
    point.y = (farY - nearY) * 0.5f + nearY;
    point.z = (farZ - nearZ) * 0.5f + nearZ;
    func_0989B0(&point, settings->texture, color, 0, settings->width * 2.2f, settings->width * 2.2f);
    Vec3_Copy(&settings->end, &point);
    return out - vertices;
}
