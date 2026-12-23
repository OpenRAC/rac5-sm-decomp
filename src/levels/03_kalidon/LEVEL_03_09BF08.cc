/* RAC5 role
 * Symbol: func_09BF08
 * Name: DrawOrientedQuad
 * Kind: descriptive
 * Subsystem: Rendering / Primitive batching
 * Confidence: high
 * Behavior: Draws one flat quad that lies on a surface. It builds two axes
 *   from the surface normal, turns them by the angle given as sine and cosine,
 *   scales them by width and height, and places the four corners around the
 *   position. For every active view it takes six vertices from the vertex pool
 *   and writes the corners with the colour; the first and last corner are
 *   repeated without colour so that the quad can follow another strip. It
 *   stops when the pool has no room left.
 * Evidence: func_125758 builds two axes that are perpendicular to a given
 *   vector. D_002B7488 and D_002B7490 are the write position and the free size
 *   of the vertex pool, and func_0986F8 allocates the mesh, as in the other
 *   batch functions of this file. LEVEL_01 0x078788 and 0x141C40 call it with
 *   a position, a direction, a texture state and two sizes. The meaning of the
 *   state bits besides the vertex format is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x09BF08; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x09BF08 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

/* The three axes of a surface. */
struct Basis {
    Vec3 up;
    Vec3 left;
    Vec3 normal;
};

struct Vertex {
    float u;
    float v;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
};

extern "C" {
extern int D_0020EAF4;
extern int D_00229878[];
extern int D_002298A0[];
extern int D_002B7488[];
extern int D_002B7490[];
extern int D_002B74A8[];
extern int D_002B74B0[];
extern int D_002B74B8[];

int func_0986F8(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
void func_125758(Vec3 *up, Vec3 *left, const Vec3 *normal);
void func_09BF08(const Vec3 *position, const Vec3 *normal, unsigned int state, unsigned int color, float width, float height, float sine, float cosine);
}

#define SET_VERTEX(at, tu, tv, color, px, py, pz) \
    do { \
        Vertex *vertex = (at); \
        vertex->u = (tu); \
        vertex->v = (tv); \
        vertex->q = 1.0f; \
        vertex->red = ((color) & 0xFF) * 0.5f; \
        vertex->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        vertex->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        vertex->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        vertex->x = (px); \
        vertex->y = (py); \
        vertex->z = (pz); \
        vertex->w = 1.0f; \
    } while (0)

/* The first and the last corner are repeated without colour, to join the strip to its neighbours. */
#define SET_QUAD(vertices, u0, v0, u1, v1, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 108 of 522 words differ */ \
        SET_VERTEX(vertices, u0, v0, 0, ax, ay, az); \
        SET_VERTEX((vertices) + 1, u0, v0, color, ax, ay, az); \
        SET_VERTEX((vertices) + 2, u0, v1, color, bx, by, bz); \
        SET_VERTEX((vertices) + 3, u1, v0, color, cx, cy, cz); \
        SET_VERTEX((vertices) + 4, u1, v1, color, dx, dy, dz); \
        SET_VERTEX((vertices) + 5, u1, v1, 0, dx, dy, dz); \
    } while (0)

static inline void Scale(Vec4 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static inline void AddScaled(Vec4 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x + out->x;
    out->y = scale * in->y + out->y;
    out->z = scale * in->z + out->z;
}

static inline Vertex *Reserve(int count, int state, unsigned int view)
{
    int format = (state >> 2) & 0xF;
    int cursor = D_002B7488[view];
    int mask = D_002298A0[format] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_002B7490[view] - (start - cursor);
    int size = D_00229878[format] * count;

    if (left < size) {
        return 0;
    }
    D_002B74B8[view] = -1;
    D_002B7490[view] = left - size;
    D_002B7488[view] = start + size;
    D_002B74A8[view] = 0;
    D_002B74B0[view] = 0;
    if (!func_0986F8(start, count, state, 0, 0, 0, view)) {
        return 0;
    }
    return (Vertex *)start;
}

void func_09BF08(const Vec3 *position, const Vec3 *normal, unsigned int state, unsigned int color, float width, float height, float sine, float cosine)
{
    unsigned int view;

    state = (state & ~0x3C) | 0x18;
    state = (state & ~3) | 1;
    for (view = 0; view < 1; view++) {
        int bit = 1 << view;

        if (D_0020EAF4 & bit) {
            Vertex *vertices = Reserve(6, state, view);
            Basis basis;
            Vec4 across;
            Vec4 along;
            float u0, v0;
            float ax, ay, az, bx, by, bz, cx, cy, cz, dx, dy, dz;
            float lowX, lowY, lowZ, highX, highY, highZ;
            float sx, sy, sz, tx, ty, tz;
            Vec3 *direction;

            if (vertices == 0) {
                return;
            }
            u0 = 0.0f;
            v0 = 0.0f;
            func_125758(&basis.up, &basis.left, normal);
            direction = &basis.normal;
            direction->x = normal->x;
            direction->y = normal->y;
            direction->z = normal->z;
            Scale(&across, &basis.left, sine);
            Scale(&along, &basis.up, -sine);
            AddScaled(&across, &basis.up, cosine);
            AddScaled(&along, &basis.left, cosine);
            sx = across.x;
            sy = across.y;
            sz = across.z;
            sx *= width;
            sy *= width;
            sz *= width;
            tx = along.x;
            ty = along.y;
            tz = along.z;
            tx *= height;
            ty *= height;
            tz *= height;
            lowX = position->x - sx;
            lowY = position->y - sy;
            lowZ = position->z - sz;
            highX = position->x + sx;
            highY = position->y + sy;
            highZ = position->z + sz;
            ax = lowX - tx;
            ay = lowY - ty;
            az = lowZ - tz;
            bx = lowX + tx;
            by = lowY + ty;
            bz = lowZ + tz;
            cx = highX - tx;
            cy = highY - ty;
            cz = highZ - tz;
            dx = highX + tx;
            dy = highY + ty;
            dz = highZ + tz;
            SET_QUAD(vertices, u0, v0, 1.0f, 1.0f, color);
        }
    }
}
