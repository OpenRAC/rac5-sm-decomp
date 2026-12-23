/* RAC5 role
 * Symbol: func_0A5B20
 * Name: DrawColoredQuad
 * Kind: descriptive
 * Subsystem: Rendering / Quads
 * Confidence: high
 * Behavior: Draws one textured quad in a single color. The four corners are
 *   the center plus and minus the two half axes, and the texture covers the
 *   quad once. It reserves six vertices in the buffer of every enabled view,
 *   writes the corners as a strip and repeats the first and the last corner
 *   without color to join it to its neighbors. It returns early when the
 *   buffer has no room.
 * Evidence: The beam function at LEVEL_08:0x1B4058 calls it with the middle
 *   of a beam, a side vector, half the beam and the color 0xFF007FFF. The room
 *   test uses D_002EB888 and D_002EB890 with the size and alignment tables
 *   D_0025A5F8 and D_0025A620, and func_0A0A10 receives the reserved vertices
 *   with the draw state. The names of the state bits are inferred from the way
 *   they index those tables.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0A5B20; one complete USA placement
 */

/* LEVEL_08.REL:0x0A5B20 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern unsigned int D_0023F334;
extern int D_0025A5F8[];
extern int D_0025A620[];
extern int D_002EB888[];
extern int D_002EB890[];
extern int D_002EB8A8[];
extern int D_002EB8B0[];
extern int D_002EB8B8[];

extern int func_0A0A10(int vertices, int count, unsigned int state, int d, int e, void *mesh, unsigned int view);

#define FORMAT(state) (((state) >> 2) & 15)

static __inline__ Vertex *AllocateVertices(unsigned int view, unsigned int state, int count)
{
    unsigned int format = FORMAT(state);
    int mask = D_0025A620[format] - 1;
    int bytes = D_0025A5F8[format] * count;
    int start = (D_002EB888[view] + mask) & ~mask;
    int room = D_002EB890[view] - (start - D_002EB888[view]);

    if (room < bytes)
        return 0;
    D_002EB8B8[view] = -1;
    D_002EB890[view] = room - bytes;
    D_002EB8A8[view] = 0;
    D_002EB8B0[view] = 0;
    D_002EB888[view] = start + bytes;
    return func_0A0A10(start, count, state, 0, 0, 0, view) ? (Vertex *)start : 0;
}

#define RED(color) ((float)((color) & 0xFF) * 0.5f)
#define GREEN(color) ((float)(((color) & 0xFF00) >> 8) * 0.5f)
#define BLUE(color) ((float)(((color) & 0xFF0000) >> 16) * 0.5f)
#define ALPHA(color) ((float)(((color) & 0xFF000000) >> 24) * 0.5f)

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

#define SET_COLOR_VERTEX(vertex, tu, tv, color, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 101 of 468 words differ */ \
        SET_VERTEX(vertex, tu, tv, RED(color), GREEN(color), BLUE(color), ALPHA(color), px, py, pz); \
    } while (0)

static __inline__ unsigned int SetFormat(unsigned int state, unsigned int format)
{
    return (state & ~0x3C) | (format << 2);
}

static __inline__ unsigned int SetMode(unsigned int state, unsigned int mode)
{
    return (state & ~3) | mode;
}

void func_0A5B20(Vec3 *center, Vec3 *right, Vec3 *up, unsigned int state, unsigned int color)
{
    unsigned int view;
    unsigned int key;

    key = SetFormat(state, 6);
    key = SetMode(key, 1);
    for (view = 0; view < 1; view++) {
        if (D_0023F334 & (1 << view)) {
            float left, top;
            float cx, cy, cz;
            float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
            float mx, my, mz, px, py, pz;
            Vertex *vertex = AllocateVertices(view, key, 6);

            if (!vertex)
                return;
            left = 0.0f;
            top = 0.0f;
            cx = center->x;
            cy = center->y;
            cz = center->z;
            mx = cx - right->x;
            my = cy - right->y;
            mz = cz - right->z;
            px = cx + right->x;
            py = cy + right->y;
            pz = cz + right->z;
            x0 = mx - up->x;
            y0 = my - up->y;
            z0 = mz - up->z;
            x2 = px - up->x;
            y2 = py - up->y;
            z2 = pz - up->z;
            x1 = mx + up->x;
            y1 = my + up->y;
            z1 = mz + up->z;
            x3 = px + up->x;
            y3 = py + up->y;
            z3 = pz + up->z;
            SET_VERTEX(&vertex[0], left, top, 0.0f, 0.0f, 0.0f, 0.0f, x0, y0, z0);
            SET_COLOR_VERTEX(&vertex[1], left, top, color, x0, y0, z0);
            SET_COLOR_VERTEX(&vertex[2], left, 1.0f, color, x1, y1, z1);
            SET_COLOR_VERTEX(&vertex[3], 1.0f, top, color, x2, y2, z2);
            SET_COLOR_VERTEX(&vertex[4], 1.0f, 1.0f, color, x3, y3, z3);
            SET_VERTEX(&vertex[5], 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, x3, y3, z3);
        }
    }
}
