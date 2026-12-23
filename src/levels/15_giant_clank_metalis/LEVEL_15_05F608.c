/* RAC5 role
 * Symbol: func_05F608
 * Name: BuildBeamVertices
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Vertex callback of a beam effect. It walks the ring of segments
 *   and writes two vertices for each one, placed on both sides of the line
 *   between the two end points so that the strip faces the camera, with width
 *   and color blended by the fraction of the segment and a scrolling texture.
 *   A black vertex closes each end of the strip. Afterwards both end colors
 *   lose alpha by the fade step, and the finished byte is set when the second
 *   one runs out. Returns the number of vertices, or zero when the ring is
 *   empty or there is room for fewer than four.
 * Evidence: The accepted function LEVEL_01:0x07A5A0 registers it together
 *   with the segment update LEVEL_01:0x108AD0, and LEVEL_01:0x07A5C8 fills the
 *   same record: the two points at +0x28, the widths, the fade step as 255
 *   divided by the life, the two colors and the scroll speeds. The camera
 *   position is read at +0x70 of the view.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x05F608, LEVEL_21.REL + 0x05F608; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x05F608 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 right, up, forward;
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
} Segment;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    Segment *segments;
    unsigned short first;
    unsigned short count;
} Node;

typedef struct {
    char pad00[0x14];
    const Vec3 *start;
    const Vec3 *end;
    float start_width;
    float end_width;
    unsigned int fade;
    unsigned int start_color;
    unsigned int end_color;
    float scroll;
    float scroll_per_segment;
    float scroll_per_frame;
    unsigned char finished;
} Beam;

typedef struct {
    Node ring;
    char pad10[4];
    Beam beam;
} Record;

typedef struct {
    char pad00[0x70];
    Vec3 position;
} Camera;

typedef struct {
    Node *node;
    Segment *segment;
    int stride;
    int offset;
} Cursor;

extern const Vec3 D_0016C608;

extern int func_0C2720(Cursor *cursor, Node *ring, int stride, int offset);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ unsigned int MixColors(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int red = (float)(a & 0xFF) * s + (float)(b & 0xFF) * t;
    int green = (float)((a >> 8) & 0xFF) * s + (float)((b >> 8) & 0xFF) * t;
    int blue = (float)((a >> 16) & 0xFF) * s + (float)((b >> 16) & 0xFF) * t;
    int alpha = (float)((a >> 24) & 0xFF) * s + (float)((b >> 24) & 0xFF) * t;

    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

static __inline__ void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ unsigned int SetAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

/* Writes one vertex: texture coordinates, a packed color and a position. */
#define SET_VERTEX(vertex, tu, tv, color, px, py, pz)                       \
    do {                                                                    \
        Vertex *out = vertex;                                               \
                                                                            \
        out->u = tu;                                                        \
        out->v = tv;                                                        \
        out->q = 1.0f;                                                      \
        out->r = (float)((color) & 0xFF) * 0.5f;                            \
        out->g = (float)(((color) & 0xFF00) >> 8) * 0.5f;                   \
        out->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f;                \
        out->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f;              \
        out->x = px;                                                        \
        out->y = py;                                                        \
        out->z = pz;                                                        \
        out->w = 1.0f;                                                      \
    } while (0)

/* Writes the black vertex at an end of the strip. */
#define SET_END_VERTEX(vertex, px, py, pz)                                  \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 86 of 629 words differ */ \
        Vertex *out = vertex;                                               \
                                                                            \
        out->u = 0.0f;                                                      \
        out->v = 0.0f;                                                      \
        out->q = 1.0f;                                                      \
        out->r = 0.0f;                                                      \
        out->g = 0.0f;                                                      \
        out->b = 0.0f;                                                      \
        out->a = 0.0f;                                                      \
        out->x = px;                                                        \
        out->y = py;                                                        \
        out->z = pz;                                                        \
        out->w = 1.0f;                                                      \
    } while (0)

int func_05F608(Vertex *vertices, int capacity, Record *record, Camera **camera)
{
    Cursor cursor;
    Basis basis;
    Beam *beam;
    Vertex *limit;
    Vertex *vertex;
    Node *node;
    Segment *segment;
    float u;
    float x2, y2, z2;
    int alpha;

    if (!func_0C2720(&cursor, &record->ring, sizeof(Segment), 0))
        return 0;
    beam = &record->beam;
    node = cursor.node;
    segment = cursor.segment;
    limit = &vertices[capacity - 1];
    if (capacity < 4)
        return 0;
    Subtract(&basis.forward, beam->end, beam->start);
    Normalize(&basis.forward);
    Copy(&basis.up, &D_0016C608);
    Cross(&basis.right, &basis.up, &basis.forward); /* the right and the up axis are not used below */
    vertex = vertices;
    SET_END_VERTEX(vertex, beam->start->x, beam->start->y, beam->start->z);
    vertex++;
    x2 = 0.0f;
    y2 = 0.0f;
    z2 = 0.0f;
    beam->scroll += beam->scroll_per_frame;
    u = beam->scroll;
    for (;;) {
        int room = (limit - vertex) / 2;
        Segment *last = segment + (room < node->count ? room : node->count);

        while (segment != last) {
            Vec3 center;
            float x, y, z;
            float dx, dy, dz;
            float axis_x, axis_y, axis_z;
            float ox, oy, oz;
            float x1, y1, z1;
            float square;
            float width;
            unsigned int color;

            Lerp(&center, beam->start, beam->end, segment->fraction);
            x = center.x;
            y = center.y;
            z = center.z;
            dx = x - (*camera)->position.x;
            dy = y - (*camera)->position.y;
            dz = z - (*camera)->position.z;
            axis_x = basis.forward.x;
            axis_y = basis.forward.y;
            axis_z = basis.forward.z;
            ox = dy * axis_z - dz * axis_y;
            oy = dz * axis_x - dx * axis_z;
            oz = dx * axis_y - dy * axis_x;
            width = beam->start_width + (beam->end_width - beam->start_width) * segment->fraction;
            square = ox * ox + oy * oy + oz * oz;
            if (square > 0.001f * 0.001f)
                width /= Sqrt(square);
            x1 = x + ox * width;
            y1 = y + oy * width;
            z1 = z + oz * width;
            x2 = x - ox * width;
            y2 = y - oy * width;
            z2 = z - oz * width;
            color = MixColors(beam->start_color, beam->end_color, segment->fraction);
            SET_VERTEX(vertex, u, 0.0f, color, x1, y1, z1);
            SET_VERTEX(vertex + 1, u, 1.0f, color, x2, y2, z2);
            vertex += 2;
            segment++;
            u += beam->scroll_per_segment;
        }
        node = node->next;
        if (node == &record->ring)
            break;
        segment = node->segments + node->first;
    }
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 41 of 629 words differ */
        vertex->x = x2;
        vertex->y = y2;
        vertex->z = z2;
        vertex->w = 1.0f;
        vertex->u = 0.0f;
        vertex->v = 0.0f;
    } while (0);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 41 of 629 words differ */
        vertex->q = 1.0f;
        vertex->r = 0.0f;
        vertex->g = 0.0f;
        vertex->b = 0.0f;
        vertex->a = 0.0f;
    } while (0);
    vertex++;
    alpha = (beam->start_color >> 24) - beam->fade;
    if (alpha < 0)
        beam->start_color = 0;
    else
        beam->start_color = SetAlpha(SetAlpha(beam->start_color, alpha), alpha);
    alpha = (beam->end_color >> 24) - beam->fade;
    if (alpha < 0) {
        beam->finished = 1;
        beam->end_color = SetAlpha(beam->end_color, 0);
    } else {
        beam->end_color = SetAlpha(beam->end_color, alpha);
    }
    return vertex - vertices;
}
