/* RAC5 role
 * Symbol: func_060888
 * Name: WriteRibbonSegmentVertices
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: medium
 * Behavior: Writes the strip vertices of one ribbon segment. For the first
 *   segment it writes two start vertices with the color of the style and the
 *   given alpha and keeps a third copy in D_001EC3A0; when the strip is joined
 *   to an earlier part it lets func_061F50 write the pair at the join instead.
 *   For the last segment of the style it writes two end vertices and a copy in
 *   D_001EC3D0, for every other one it calls func_061F50 for the next pair.
 * Evidence: Each vertex is a 48-byte record with texture coordinates scaled
 *   by 1/32768, four colors halved from bytes and a position with w = 1. The
 *   segment index is compared with the count of the style, and the packed
 *   color takes its low 24 bits from the style and its high byte from the
 *   alpha argument. What the ribbon is used for in the game is not shown here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x060888; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x060888 */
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
    char pad_04[0x24];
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

extern Vertex D_001EC3A0;
extern Vertex D_001EC3D0;
extern Vertex D_001EC368;

extern void func_061F50(const Ribbon *ribbon, const Segment *segment, Vertex *vertices, const Vec3 *side, int row, const Vec3 *normal,
                        unsigned int color, const float *texture, float position, unsigned char anchored, Vertex *copy, unsigned char restart);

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

void func_060888(const Ribbon *ribbon, const Segment *segment, Vertex *vertices, const Vec3 *side, const Vec3 *normal, unsigned char joined,
                 const float *start_position, const float *end_position, const unsigned int *alpha, const float *texture)
{
    const RibbonStyle *style = ribbon->style;
    unsigned int color = (style->color & 0xFFFFFF) | (*alpha << 24);
    int newest = 0;
    int row;
    int last;

    if (!joined) {
        int index;

        newest = ribbon->state == 2;
        index = segment->index * 2;
        row = index + 2;
        if (index == 0) {
            const Vec3 *position = ribbon->start;
            unsigned int u = 0x8000;

            SET_VERTEX(&vertices[0], PACK_TEXTURE(u, 0x8000), color, position);
            SET_VERTEX(&vertices[1], PACK_TEXTURE(u, 0), color, position);
            SET_VERTEX(&D_001EC3A0, PACK_TEXTURE(u, 0x8000), color, position);
        }
    } else {
        int index;

        vertices += ribbon->vertex_base + 4;
        index = (segment->index - ribbon->first) * 2;
        row = index + 2;
        if (index == 0) {
            int anchored = 1;

            if (segment->index == ribbon->first && ribbon->state == 2)
                anchored = 0;
            func_061F50(ribbon, segment, vertices, side, 0, normal, color, ribbon->tail, *start_position, anchored, &D_001EC368, 1);
            texture = 0;
        }
    }
    last = segment->index;
    if (last == style->count - 1) {
        const Vec3 *position = ribbon->end;
        unsigned int u = (last & 1) << 15;

        SET_VERTEX(&vertices[row], PACK_TEXTURE(u, 0x8000), color, position);
        SET_VERTEX(&vertices[row + 1], PACK_TEXTURE(u, 0), color, position);
        SET_VERTEX(&D_001EC3D0, PACK_TEXTURE(u, 0x8000), color, position);
    } else {
        func_061F50(ribbon, segment, vertices, side, row, normal, color, texture, *end_position, newest, 0, 0);
    }
}
