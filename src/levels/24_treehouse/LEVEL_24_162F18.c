/* RAC5 role
 * Symbol: func_162F18
 * Name: BuildCircleMeshes
 * Kind: descriptive
 * Subsystem: Graphics / Mesh setup
 * Confidence: high
 * Behavior: Fills a two by two table of circle meshes. For each cell the
 *   segment count is the column's base count times 1 or 3 by row, and the
 *   column's inner radius picks the shape: a full disc from 1.0 up, a ring
 *   above 0, else an outline. It stores the vertex count of that shape and
 *   calls the matching builder over a full turn.
 * Evidence: The three builders func_096A18, func_0972C8 and func_096490 take
 *   the vertex storage, count, segments, a start angle of 0 and an end angle
 *   of two pi, and only func_0972C8 reads the inner radius. The third word of
 *   each mesh is not used here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x162F18; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x162F18 */
typedef struct {
    int vertices;
    int count;
    int unk_08;
} Mesh;

typedef struct {
    int segments;
    float inner;
} Shape;

extern Mesh D_00360AAC[2][2];
extern Shape D_001F0E70[2];

extern void func_096A18(int vertices, int count, int segments, int flags, float start, float end);
extern void func_0972C8(int vertices, int count, int segments, int flags, float start, float end, float inner);
extern void func_096490(int vertices, int count, int segments, int flags, float start, float end);

static __inline__ Mesh *GetMesh(int row, int column)
{
    return &D_00360AAC[row][column];
}

static __inline__ int OutlineCount(int segments)
{
    return (segments + 1) * 2;
}

static __inline__ int DiscCount(int segments)
{
    return OutlineCount(segments) + (OutlineCount(segments) + 1);
}

static __inline__ int RingCount(int segments)
{
    int side = OutlineCount(segments);
    int cap = side + 1;

    return side + cap + cap;
}

static __inline__ void BuildMesh(Mesh *mesh, int segments, float inner)
{
    if (inner >= 1.0f) {
        mesh->count = DiscCount(segments);
        func_096A18(mesh->vertices, mesh->count, segments, 0, 0.0f, 6.2831855f);
    } else if (inner > 0.0f) {
        mesh->count = RingCount(segments);
        func_0972C8(mesh->vertices, mesh->count, segments, 0, 0.0f, 6.2831855f, inner);
    } else {
        mesh->count = OutlineCount(segments);
        func_096490(mesh->vertices, mesh->count, segments, 0, 0.0f, 6.2831855f);
    }
}

void func_162F18(void)
{
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j != 2; j++) {
            const Shape *shape = &D_001F0E70[j];

            BuildMesh(GetMesh(i, j), shape->segments * (i * 2 + 1), shape->inner);
        }
    }
}
