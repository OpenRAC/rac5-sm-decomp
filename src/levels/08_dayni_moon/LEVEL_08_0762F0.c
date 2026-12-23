/* RAC5 role
 * Symbol: func_0762F0
 * Name: WriteGrowingRibbonVertices
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: medium
 * Behavior: Writes the strip vertices of one ribbon segment at a given
 *   position on the curve. At position zero it writes the two start vertices
 *   of the ribbon and a copy in D_00288F60. For the last segment of the style
 *   it writes the two end vertices and a copy in D_00288F90 and stores the
 *   segment number in D_0023D924. For every other segment it lets func_076DB0
 *   write the pair, with a third vertex kept in D_00288F60 or D_00288F90 when
 *   the row is the first one or the highest so far.
 * Evidence: The vertices have the 48-byte layout, the texture scale of
 *   1/32768 and the halved colours of the neighbours LEVEL_01:0x06FEA0 and
 *   func_076DB0, and the caller at 0x06E480 passes the same ribbon, segment
 *   and control point. The purpose of the kept vertices follows from the
 *   copies that the caller puts at the ends of the strip.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0762F0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0762F0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    int count;
    char pad_04[0x1C];
    int layout;
    char pad_24[4];
    unsigned int color;
} RibbonStyle;

typedef struct {
    char pad_00[0x14];
    const Vec3 *start;
    const Vec3 *end;
    const Vec3 *offset;
    const RibbonStyle *style;
    char pad_24[4];
    float tail[2];
    signed char state;
    char pad_31;
    unsigned char vertex_base;
    char pad_33[3];
    signed char first;
    signed char last;
} Ribbon;

typedef struct {
    char pad_00[0x25];
    signed char index;
    char pad_26[2];
} Segment;

extern Vertex D_00288F60;
extern Vertex D_00288F90;
extern unsigned int D_0023D924;

extern void func_076DB0(const Ribbon *ribbon, const Segment *segment, Vertex *vertices, const Vec3 *side, int row, const Vec3 *normal,
                        unsigned int color, const float *texture, float position, unsigned char anchored, Vertex *copy, unsigned char restart);

static __inline__ float GetTextureColumn(int index)
{
    return index & 1 ? 1.0f : 0.0f;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->r = (float)(color & 0xFF) * 0.5f;
    v->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void SetPosition(Vertex *v, const Vec3 *position)
{
    v->x = position->x;
    v->y = position->y;
    v->z = position->z;
    v->w = 1.0f;
}

#define SET_VERTEX(vertex, uv, color, position) \
    do { \
        Vertex *v = (vertex); \
\
        v->s = (float)((uv) & 0xFFFF) * 3.0517578125e-05f; \
        v->t = (float)(((uv) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        v->q = 1.0f; \
        SetColor(v, color); \
        SetPosition(v, position); \
    } while (0)

#define PACK_TEXTURE(u, v) ((u) | ((unsigned int)(v) << 16))

#define SET_CORNER(vertex, u, v_, color, position) \
    do { \
        Vertex *v = (vertex); \
\
        v->s = (u); \
        v->t = (v_); \
        v->q = 1.0f; \
        SetColor(v, color); \
        SetPosition(v, position); \
    } while (0)

void func_0762F0(const Ribbon *ribbon, const Segment *segment, Vertex *vertices, const Vec3 *control, const Vec3 *normal, const float *position,
                 const unsigned int *alpha, signed char base, const float *texture, unsigned char anchored)
{
    const RibbonStyle *style = ribbon->style;
    const Vec3 *start = ribbon->start;
    const Vec3 *end = ribbon->end;
    unsigned int color = (style->color & 0xFFFFFF) | (*alpha << 24);
    int index = segment->index;
    int skipped = base - 2;
    int row = index * 2 - skipped;

    if (*position == 0.0f) {
        unsigned int u = 0x8000;

        SET_VERTEX(&vertices[0], PACK_TEXTURE(u, 0x8000), color, start);
        SET_VERTEX(&vertices[1], PACK_TEXTURE(u, 0), color, start);
        SET_VERTEX(&D_00288F60, PACK_TEXTURE(u, 0x8000), color, start);
    } else if (index == style->count - 1) {
        unsigned int u = (index & 1) << 15;

        SET_CORNER(&vertices[row], GetTextureColumn(index), 1.0f, color, end);
        SET_VERTEX(&vertices[row + 1], PACK_TEXTURE(u, 0), color, end);
        SET_CORNER(&D_00288F90, GetTextureColumn(segment->index), 1.0f, color, end);
        D_0023D924 = segment->index;
    } else {
        Vertex *copy = 0;

        if (ribbon->state == 2) {
            if (row != 2) {
                if (index >= D_0023D924) {
                    D_0023D924 = index;
                    copy = &D_00288F90;
                }
            } else {
                copy = &D_00288F60;
            }
        } else if (row == 2 && style->layout == 3) {
            copy = &D_00288F60;
        } else if (segment->index >= D_0023D924) {
            D_0023D924 = segment->index;
            copy = &D_00288F90;
        }
        func_076DB0(ribbon, segment, vertices, control, row, normal, color, texture, *position, anchored, copy, 1);
    }
}
