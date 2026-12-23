/* RAC5 role
 * Symbol: func_09AEB8
 * Name: DrawFlatLine
 * Kind: descriptive
 * Subsystem: Engine / Draw
 * Confidence: medium
 * Behavior: Draws a primitive of two points in one color for each enabled
 *   view. It aligns the write position of the view, checks that two vertices
 *   of the format selected by the state value fit, updates the write position
 *   and the space left, resets three words and queues the vertices. Each
 *   vertex then gets its integer position converted to float and the four
 *   color bytes scaled by one half. When no space is left it returns at once.
 * Evidence: D_0029C608 and D_0029C610 are the write position and the space
 *   left, D_002109A0 and D_00210978 give the alignment and the vertex size per
 *   format, and func_098970 is the accepted queue function for primitives. The
 *   data is followed by the source name ENGINE/draw.cpp. That the two points
 *   form a line is assumed from their number.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x09AEB8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x09AEB8 */
typedef struct {
    int s;
    int t;
    float q;
    float pad_0C;
    float color[4];
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern unsigned int D_001F6474;
extern int D_00210978[];
extern int D_002109A0[];
extern int D_0029C608[];
extern int D_0029C610[];
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];

extern int func_098970(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);

static __inline__ Vertex *Reserve(int count, int state, unsigned int view)
{
    int cursor = D_0029C608[view];
    int mask = D_002109A0[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_0029C610[view] - (start - cursor);
    int size = D_00210978[(state >> 2) & 0xF] * count;
    int end;

    if (left < size)
        return 0;
    end = start + size;
    left -= size;
    D_0029C628[view] = 0;
    D_0029C630[view] = 0;
    D_0029C638[view] = -1;
    D_0029C610[view] = left;
    D_0029C608[view] = end;
    if (!func_098970(start, count, state, 0, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

static __inline__ void SetPosition(Vertex *v, int x, int y, int z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->color[0] = (float)(color & 0xFF) * 0.5f;
    v->color[1] = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->color[2] = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->color[3] = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

/* Fills the vertex that ends the line. */
#define SET_LAST_VERTEX(at, px, py, pz, rgba) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        Vertex *last = (at);                  \
                                              \
        last->s = 0;                          \
        last->t = 0;                          \
        last->q = 1.0f;                       \
        SetColor(last, rgba);                 \
        SetPosition(last, px, py, pz);        \
    } while (0)

#define SET_LINE(v, ax, ay, bx, by, depth, rgba)       \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 16 bytes shorter */ \
        (v)->s = 0;                                    \
        (v)->t = 0;                                    \
        SetPosition(v, ax, ay, depth);                 \
        SetColor(v, rgba);                             \
        SET_LAST_VERTEX((v) + 1, bx, by, depth, rgba); \
    } while (0)

void func_09AEB8(int x0, int y0, int x1, int y1, int z, unsigned int color, int state)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001F6474 & (1 << view)) {
            Vertex *v = Reserve(2, state, view);

            if (v == 0)
                return;
            SET_LINE(v, x0, y0, x1, y1, z, color);
        }
    }
}
