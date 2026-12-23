/* RAC5 role
 * Symbol: func_161C50
 * Name: DrawTimedPointShape
 * Kind: descriptive
 * Subsystem: Rendering / Immediate vertices
 * Confidence: medium
 * Behavior: Reserves ten vertices in the current vertex buffer for the
 *   material state D_0021FCDC and fills them with ten fixed points placed in
 *   the space of the given matrix, a little in front of it. All vertices get
 *   one color, blended between green and red by a frame counter divided by 30;
 *   a flag of the actor's state swaps the two ends of the blend. Nothing is
 *   drawn when the buffer has no room or the draw packet cannot be started.
 * Evidence: The size and alignment of a vertex come from the tables
 *   D_00229878 and D_002298A0 indexed by four bits of the state, the buffer
 *   pointer and the space left are D_002B7488 and D_002B7490, and func_0986F8
 *   starts the packet as in the accepted draw functions. func_11F1C0 blends
 *   the same two colors as in LEVEL_03:0x162B90. The object that owns the
 *   shape is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x161C50; one complete USA placement
 */

/* LEVEL_03.REL:0x161C50 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float u, v, q;
    float pad0C;
    float color[4];
    Vec3 position;
    float w;
} Vertex;

typedef struct {
    char pad00[0x66];
    unsigned char reversed;
    unsigned char frame;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Actor;

extern int D_0021FCDC;
extern int D_00229878[];
extern int D_002298A0[];
extern int D_002B7488[];
extern int D_002B7490[];
extern int D_002B74A8[];
extern int D_002B74B0[];
extern int D_002B74B8[];
extern Vec3 D_00238ED0[];

extern int func_0986F8(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern unsigned int func_11F1C0(unsigned int a, unsigned int b, float t);

#define SET_VERTEX(vertex, x_, y_, z_, rgba, scale)                      \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        (vertex)->u = 0.0f;                                              \
        (vertex)->v = 0.0f;                                              \
        (vertex)->q = 1.0f;                                              \
        (vertex)->color[0] = ((rgba) & 0xFF) * (scale);                  \
        (vertex)->color[1] = (((rgba) & 0xFF00) >> 8) * (scale);         \
        (vertex)->color[2] = (((rgba) & 0xFF0000) >> 16) * (scale);      \
        (vertex)->color[3] = (((rgba) & 0xFF000000) >> 24) * (scale);    \
        (vertex)->position.x = (x_);                                     \
        (vertex)->position.y = (y_);                                     \
        (vertex)->position.z = (z_);                                     \
        (vertex)->w = 1.0f;                                              \
    } while (0)

static __inline__ Vertex *AllocateVertices(int state, int count, int mode, unsigned int view)
{
    int align = D_002298A0[(state >> 2) & 15] - 1;
    int size = D_00229878[(state >> 2) & 15] * count;
    int start = (D_002B7488[view] + align) & ~align;
    int left = D_002B7490[view] - (start - D_002B7488[view]);
    int end;

    if (left < size) {
        return 0;
    }
    D_002B74A8[view] = 0;
    D_002B74B0[view] = 0;
    D_002B74B8[view] = -1;
    end = start + size;
    D_002B7490[view] = left - size;
    D_002B7488[view] = end;
    if (!func_0986F8(start, count, state, mode, 0, 0, view)) {
        return 0;
    }
    return (Vertex *)start;
}

void func_161C50(Actor *actor, const Matrix *matrix)
{
    State *state = actor->state;
    Vertex *vertex = AllocateVertices(D_0021FCDC, 10, 10, 0);
    float t = state->frame / 30.0f;
    unsigned int color = state->reversed ? func_11F1C0(0x3330FF50, 0x330000FF, t) : func_11F1C0(0x330000FF, 0x3330FF50, t);
    unsigned int i;

    color = (color & 0xFFFFFF) | 0x8F000000;
    if (vertex != 0) {
        const Vec3 *point = D_00238ED0;
        const Vec4 *up = &matrix->up;
        const Vec4 *forward = &matrix->forward;

        for (i = 0; i < 10; i++) {
            float x = matrix->position.x + up->x * point->x + forward->x * point->y + matrix->right.x * (point->z + 0.01f);
            float y = matrix->position.y + up->y * point->x + forward->y * point->y + matrix->right.y * (point->z + 0.01f);
            float z = matrix->position.z + up->z * point->x + forward->z * point->y + matrix->right.z * (point->z + 0.01f);

            SET_VERTEX(vertex, x, y, z, color, 0.5f);
            point++;
            vertex++;
        }
    }
}
