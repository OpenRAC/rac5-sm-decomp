/* RAC5 role
 * Symbol: func_076DB0
 * Name: WriteRibbonRowVertices
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Writes the two strip vertices of one row of a ribbon. It takes
 *   the point of a quadratic curve through the ribbon start, a control point
 *   and the ribbon end, moves it by the drift offset and along the normal, and
 *   widens it to both sides at right angles to the ribbon and the view
 *   direction. Depending on the arguments it also copies one of the two
 *   vertices to a second place, and it fills D_00288EF8 when the row reaches
 *   the vertex held in D_00288F58.
 * Evidence: The caller at 0x06FEA0 writes the first and last rows of the
 *   same strip itself with the same 48-byte vertex and texture scale of
 *   1/32768. The segment blends its height and drift between two values when
 *   its moving flag is set. The purpose of the copied vertices is not
 *   established beyond their use as neighbours of the strip.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x076DB0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x076DB0 */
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
    float width;
} RibbonStyle;

typedef struct {
    char pad_00[0x14];
    const Vec3 *start;
    const Vec3 *end;
    const Vec3 *offset;
    const RibbonStyle *style;
} Ribbon;

typedef struct {
    char pad_00[8];
    float blend;
    float height;
    float drift;
    float next_height;
    float next_drift;
    float fraction;
    char pad_20[5];
    signed char index;
    char pad_26;
    signed char moving;
} Segment;

typedef struct {
    char pad_00[0x70];
    Vec3 position;
} Camera;

extern int D_00237F98;
extern Vertex D_00288EF8;
extern Vertex *D_00288F58;

extern float sqrtf(float x);
extern const Camera *func_0A13C8(int view, int eye);

static __inline__ float GetHeight(const Segment *segment)
{
    if (segment->moving > 0)
        return (segment->next_height - segment->height) * segment->fraction + segment->height;
    return segment->height;
}

static __inline__ float GetDrift(const Segment *segment)
{
    if (segment->moving > 0)
        return (segment->next_drift - segment->drift) * segment->fraction + segment->drift;
    return segment->drift;
}

static __inline__ float Blend(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->r = (float)(color & 0xFF) * 0.5f;
    v->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ void SetPosition(Vertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

#define SET_VERTEX(vertex, uv, color, x, y, z) \
    do { \
        Vertex *v = (vertex); \
\
        v->s = (float)((uv) & 0xFFFF) * 3.0517578125e-05f; \
        v->t = (float)(((uv) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        v->q = 1.0f; \
        SetColor(v, color); \
        SetPosition(v, x, y, z); \
    } while (0)

#define PACK_TEXTURE(u, v) ((u) | ((unsigned int)(v) << 16))

void func_076DB0(const Ribbon *ribbon, const Segment *segment, Vertex *vertices, const Vec3 *control, int row, const Vec3 *normal,
                 unsigned int color, const float *texture, float position, unsigned char anchored, Vertex *copy, unsigned char restart)
{
    const Vec3 *eye = &func_0A13C8(D_00237F98, 0)->position;
    const RibbonStyle *style = ribbon->style;
    const Vec3 *start = ribbon->start;
    const Vec3 *end = ribbon->end;
    Vec3 offset;
    float height;
    float drift;
    float rest;
    float start_weight;
    float control_weight;
    float end_weight;
    float center_x, center_y, center_z;
    float along_x, along_y, along_z;
    float view_x, view_y, view_z;
    float across_x, across_y, across_z;
    float x, y, z;
    int index;
    float length;
    float half;
    unsigned int u;

    if (texture != 0) {
        if (anchored) {
            height = Blend(GetHeight(segment), texture[0], segment->blend);
            drift = Blend(GetDrift(segment), texture[1], segment->blend);
        } else {
            height = Blend(texture[0], GetHeight(segment), segment->blend);
            drift = Blend(texture[1], GetDrift(segment), segment->blend);
        }
    } else {
        height = GetHeight(segment);
        drift = GetDrift(segment);
    }
    Scale(&offset, drift, ribbon->offset);
    rest = 1.0f - position;
    control_weight = rest * position;
    start_weight = rest * rest;
    end_weight = position * position;
    center_x = start->x * start_weight + control->x * 2.0f * control_weight + end->x * end_weight + offset.x + normal->x * height;
    center_y = start->y * start_weight + control->y * 2.0f * control_weight + end->y * end_weight + offset.y + normal->y * height;
    center_z = start->z * start_weight + control->z * 2.0f * control_weight + end->z * end_weight + offset.z + normal->z * height;
    along_x = end->x - start->x;
    along_y = end->y - start->y;
    along_z = end->z - start->z;
    view_x = center_x - eye->x;
    view_y = center_y - eye->y;
    view_z = center_z - eye->z;
    across_x = along_y * view_z - along_z * view_y;
    across_y = along_z * view_x - along_x * view_z;
    across_z = along_x * view_y - along_y * view_x;
    length = sqrtf(across_x * across_x + across_y * across_y + across_z * across_z);
    half = style->width / length * 0.5f;
    across_x *= half;
    across_y *= half;
    across_z *= half;
    index = segment->index;
    u = (index & 1) << 15;

    x = center_x + across_x;
    y = center_y + across_y;
    z = center_z + across_z;
    SET_VERTEX(&vertices[row], PACK_TEXTURE(u, 0x8000), color, x, y, z);
    if (copy != 0 && restart)
        SET_VERTEX(copy, PACK_TEXTURE(u, 0x8000), color, x, y, z);
    if (&vertices[row] == D_00288F58)
        SET_VERTEX(&D_00288EF8, PACK_TEXTURE(u, 0), color, x, y, z);

    x = center_x - across_x;
    y = center_y - across_y;
    z = center_z - across_z;
    SET_VERTEX(&vertices[row + 1], PACK_TEXTURE(u, 0), color, x, y, z);
    if (copy != 0 && !restart)
        SET_VERTEX(copy, PACK_TEXTURE(u, 0x8000), color, x, y, z);
    if (&vertices[row + 1] == D_00288F58)
        SET_VERTEX(&D_00288EF8, PACK_TEXTURE(u, 0), color, x, y, z);
}
