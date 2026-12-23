/* RAC5 role
 * Symbol: func_179400
 * Name: DrawPathGlowSprites
 * Kind: descriptive
 * Subsystem: Effects / Glow sprites
 * Confidence: high
 * Behavior: Draws a camera-facing sprite for every point of every path in
 *   the global object list. A point further than 128 units from the camera is
 *   skipped; the others are moved toward the camera by the offset of the
 *   entry, projected, clipped against the screen and written as a pair of
 *   vertices with the color of the object. It stops when the vertex buffer is
 *   full, then advances the buffer of every enabled view and submits the
 *   sprites with the global draw state.
 * Evidence: The camera matrix, the eye at 0x70 and the screen offsets, clip
 *   limits and scales from 0xC0 on are read as in the other sprite builders.
 *   func_099350 returns the texture size of the draw state D_00395EC8,
 *   D_0029C608 and D_0029C610 hold the write address and the room of each
 *   view, D_00210978 holds the vertex sizes and func_098970 submits a buffer.
 *   What the objects of D_002079E4 show is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x179400; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x179400 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    char pad00[4];
    Point *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[4];
    float size;
    float offset;
    Path *path;
} Glow;

typedef struct {
    char pad00[0x54];
    Glow *glow;
    char pad58[0x10];
    unsigned int color;
    char pad6C[0x14];
} Object;

typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x20];
    unsigned int count;
} ObjectList;

typedef struct {
    float m[4][4];
    char pad40[0x30];
    Vec3 eye;
    char pad7C[0x44];
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
} Camera;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern unsigned int D_00395EC8;
extern unsigned int D_001F6474;
extern unsigned int D_002109A4;
extern unsigned int D_00210978[];
extern unsigned int D_0029C608[];
extern unsigned int D_0029C610[];
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];
extern ObjectList *D_002079E4;

extern void func_099350(unsigned int *u, unsigned int *v, unsigned int texture);
extern int func_098970(unsigned int vertices, int count, unsigned int state, int d, int e, void *mesh, unsigned int view);
extern float sqrtf(float x);

static __inline__ void Vec3_Sub(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ float LengthSquared(Vec3 *a)
{
    return a->x * a->x + a->y * a->y + a->z * a->z;
}

static __inline__ float Row(float x, float y, float z, float a, float b, float c, float d)
{
    return x * a + y * b + z * c + d;
}

static __inline__ unsigned int BeginVertices(void)
{
    unsigned int view;
    unsigned int mask = D_002109A4 - 1;

    for (view = 0; view < 1; view++) {
        if (D_001F6474 & (1 << view)) {
            unsigned int aligned = (D_0029C608[view] + mask) & ~mask;

            D_0029C610[view] -= aligned - D_0029C608[view];
            D_0029C608[view] = aligned;
        }
    }
    return D_0029C608[0];
}

static __inline__ void Advance(unsigned int bytes, unsigned int view)
{
    D_0029C608[view] += bytes;
    D_0029C610[view] -= bytes;
}

static __inline__ unsigned int VertexBytes(int count, unsigned int state)
{
    return count * D_00210978[(state >> 2) & 15];
}

static __inline__ void EndVertices(int count, int total, unsigned int state, int primitive)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001F6474 & (1 << view)) {
            unsigned int vertices = D_0029C608[view];

            D_0029C628[view] = 0;
            D_0029C630[view] = 0;
            D_0029C638[view] = -1;
            Advance(VertexBytes(total, state), view);
            func_098970(vertices, count, state, primitive, 0, 0, view);
        }
    }
}

#define RED(color) ((float)((color) & 0xFF) * 0.5f)
#define GREEN(color) ((float)(((color) & 0xFF00) >> 8) * 0.5f)
#define BLUE(color) ((float)(((color) & 0xFF0000) >> 16) * 0.5f)
#define ALPHA(color) ((float)(((color) & 0xFF000000) >> 24) * 0.5f)

#define SET_VERTEX(vertex, tu, tv, color, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 21 of 560 words differ */ \
        Vertex *second = (vertex); \
 \
        second->u = (tu); \
        second->v = (tv); \
        second->q = 1.0f; \
        second->r = RED(color); \
        second->g = GREEN(color); \
        second->b = BLUE(color); \
        second->a = ALPHA(color); \
        second->x = (px); \
        second->y = (py); \
        second->z = (pz); \
        second->w = 1.0f; \
    } while (0)

#define SET_SPRITE(vertex, u0, v0, u1, v1, color, left, top, right, bottom, depth) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 43 of 560 words differ */ \
        Vertex *first = (vertex); \
 \
        first->u = (u0); \
        first->v = (v0); \
        first->x = (left); \
        first->y = (top); \
        first->z = (depth); \
        first->w = 1.0f; \
        first->r = RED(color); \
        first->g = GREEN(color); \
        first->b = BLUE(color); \
        first->a = ALPHA(color); \
        SET_VERTEX((vertex) + 1, u1, v1, color, right, bottom, depth); \
    } while (0)

void func_179400(Camera *camera)
{
    Vec3 pos;
    unsigned int width, height;
    unsigned int textureSize;
    Vec3 *eye = &camera->eye;
    float offsetX, offsetY, offsetZ, clipX, clipY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    Vertex *start, *vertex;
    int available;
    Object *object, *end;
    int count;
    int total;

    func_099350(&width, &height, (D_00395EC8 >> 16) & 0x7FF);
    textureSize = width | (height << 16);
    offsetX = camera->offsetX;
    offsetY = camera->offsetY;
    offsetZ = camera->offsetZ;
    clipX = camera->clipX;
    clipY = camera->clipY;
    scaleX = camera->scaleX;
    scaleY = camera->scaleY;
    m00 = camera->m[0][0];
    m01 = camera->m[0][1];
    m02 = camera->m[0][2];
    m03 = camera->m[0][3];
    m10 = camera->m[1][0];
    m11 = camera->m[1][1];
    m12 = camera->m[1][2];
    m13 = camera->m[1][3];
    m20 = camera->m[2][0];
    m21 = camera->m[2][1];
    m22 = camera->m[2][2];
    m23 = camera->m[2][3];
    m30 = camera->m[3][0];
    m31 = camera->m[3][1];
    m32 = camera->m[3][2];
    m33 = camera->m[3][3];

    start = (Vertex *)BeginVertices();
    available = (D_0029C610[0] >> 1) / D_00210978[1];
    vertex = start;
    if (available == 0)
        return;

    end = D_002079E4->objects + D_002079E4->count;
    for (object = D_002079E4->objects; object != end; object++) {
        Glow *glow = object->glow;
        float size = glow->size;
        float offset = glow->offset;
        Path *path = glow->path;
        unsigned int color = object->color;
        int i;

        for (i = 0; i < path->count; i++) {
            Vec3 *point = (Vec3 *)&path->points[i];
            float length2, shift;
            float w, x, y, z;
            float inv, extent, rx, ry, cx, cy, cz, ax, ay;
            int x0, y0, x1, y1, z0;

            Vec3_Sub(&pos, eye, point);
            length2 = LengthSquared(&pos);
            if (length2 > 16384.0f)
                continue;
            shift = offset / sqrtf(length2);
            pos.x *= shift;
            pos.y *= shift;
            pos.z *= shift;
            pos.x += point->x;
            pos.y += point->y;
            pos.z += point->z;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                x = Row(pos.x, pos.y, pos.z, m00, m10, m20, m30);
                y = Row(pos.x, pos.y, pos.z, m01, m11, m21, m31);
                z = Row(pos.x, pos.y, pos.z, m02, m12, m22, m32);
                w = Row(pos.x, pos.y, pos.z, m03, m13, m23, m33);
                if (w < size)
                    goto next;
                inv = 1.0f / w;
                x *= inv;
                y *= inv;
                z *= inv;
                extent = size * inv;
                rx = scaleX * extent;
                ry = scaleY * extent;
                cx = offsetX + x;
                cy = offsetY + y;
                cz = offsetZ + z;
                ax = __builtin_fabsf(x) - rx;
                ay = __builtin_fabsf(y) - ry;
                x0 = (int)(cx - rx);
                y0 = (int)(cy - ry);
                x1 = (int)(cx + rx);
                y1 = (int)(cy + ry);
                z0 = (int)cz;
                if (clipX < ax)
                    goto next;
                if (clipY < ay)
                    goto next;
            } while (0);
            SET_SPRITE(vertex, 0.0f, 0.0f, (float)(textureSize & 0xFFFF), (float)((textureSize >> 16) & 0xFFFF), color,
                       (float)x0, (float)y0, (float)x1, (float)y1, (float)z0);
            vertex += 2;
            if (--available <= 0)
                goto submit;
        next:
            ;
        }
    }

submit:
    count = vertex - start;
    total = count;
    if (count)
        EndVertices(count, total, D_00395EC8, 2);
}
