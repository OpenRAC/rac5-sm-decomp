/* RAC5 role
 * Symbol: func_109060
 * Name: BuildSegmentRibbon
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Writes the vertex strip of a ribbon between two points. It asks
 *   func_0EB6F0 for the first sample, advances the texture offset, and for
 *   each sample writes two corners beside the point at its fraction of the
 *   segment, turned to the camera, with a width and a color blended from the
 *   start to the end values. A colorless vertex opens and closes the strip. It
 *   returns the number of vertices, or 0 when there is no sample or room for
 *   fewer than four vertices.
 * Evidence: The accepted functions at LEVEL_10:0x19AD80 and 0x1A5B38
 *   register this address as a render callback. The end points and the
 *   settings are those that SampleSegmentPoints at LEVEL_10:0x1099B8 stores.
 *   The eye position is read from the view at offset 0x70. The settings member
 *   at offset 0x14 of the batch list is not used here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x109060; one complete USA placement
 */

/* LEVEL_10.REL:0x109060 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 left;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    float reserved;
    float fraction;
    float unknown[3];
} Sample;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Sample *samples;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    Batch *batch;
    Sample *sample;
} Cursor;

typedef struct {
    const Vec3 *start;
    const Vec3 *end;
    float start_width;
    float end_width;
    float texture_offset;
    float texture_step;
    float texture_scroll;
    unsigned int start_color;
    unsigned int end_color;
} Ribbon;

typedef struct {
    Batch batches;
    int reserved;
    Ribbon ribbon;
} Trail;

typedef struct {
    float u, v, q, pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad_00[0x70];
    Vec3 eye;
} View;

typedef struct {
    const View *view;
} Context;

extern Vec3 D_00220E08;

extern float sqrtf(float x);
extern int func_0EB6F0(Cursor *cursor, Batch *batches, int stride, int float_offset);

#define SET_TEXTURE(vertex, s, t) \
    (vertex)->u = (s); \
    (vertex)->v = (t); \
    (vertex)->q = 1.0f

#define CLEAR_COLOR(vertex) \
    (vertex)->r = 0.0f; \
    (vertex)->g = 0.0f; \
    (vertex)->b = 0.0f; \
    (vertex)->a = 0.0f

#define SET_COLOR(vertex, color) \
    (vertex)->r = ((color) & 0xFF) * 0.5f; \
    (vertex)->g = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->a = (((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(vertex, left, top, depth) \
    (vertex)->x = (left); \
    (vertex)->y = (top); \
    (vertex)->z = (depth); \
    (vertex)->w = 1.0f

#define SET_VERTEX(vertex, s, t, color, left, top, depth) \
    do { \
        Vertex *corner = (vertex); \
        SET_TEXTURE(corner, s, t); \
        SET_COLOR(corner, color); \
        SET_POSITION(corner, left, top, depth); \
    } while (0)

#define SET_CLEAR_VERTEX(vertex, s, t, left, top, depth) \
    do { \
        SET_TEXTURE(vertex, s, t); \
        CLEAR_COLOR(vertex); \
        SET_POSITION(vertex, left, top, depth); \
    } while (0)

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
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.3841858e-07f)) {
        float inverse = 1.0f / Sqrt(squared);

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Blend(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ unsigned int BlendColor(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int red = (a & 0xFF) * s + (b & 0xFF) * t;
    int green = ((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t;
    int blue = ((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t;
    int alpha = ((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t;

    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

int func_109060(Vertex *vertices, int capacity, Trail *trail, const Context *context)
{
    Cursor cursor;
    Ribbon *ribbon;
    Basis basis;
    Batch *batch;
    Sample *sample;
    Vertex *out;
    Vertex *last;
    float x, y, z;
    float u;

    if (!func_0EB6F0(&cursor, &trail->batches, sizeof(Sample), 0))
        return 0;
    ribbon = &trail->ribbon;
    batch = cursor.batch;
    sample = cursor.sample;
    last = &vertices[capacity - 1];
    if (capacity < 4)
        return 0;
    Subtract(&basis.forward, ribbon->end, ribbon->start);
    Normalize(&basis.forward);
    Copy(&basis.up, &D_00220E08);
    Cross(&basis.left, &basis.up, &basis.forward);
    out = vertices;
    SET_CLEAR_VERTEX(out, 0.0f, 0.0f, ribbon->start->x, ribbon->start->y, ribbon->start->z);
    out++;
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    ribbon->texture_offset += ribbon->texture_scroll;
    u = ribbon->texture_offset;
    for (;;) {
        int count = batch->count;
        int space = (last - out) / 2;
        Sample *stop;

        if (space < count)
            count = space;
        stop = sample + count;
        for (; sample != stop; sample++) {
            Vec3 center;
            float center_x, center_y, center_z;
            float dx, dy, dz;
            float side_x, side_y, side_z;
            float offset_x, offset_y, offset_z;
            float width;
            float squared;
            float top_x, top_y, top_z;
            unsigned int color;

            Blend(&center, ribbon->start, ribbon->end, sample->fraction);
            center_x = center.x;
            center_y = center.y;
            center_z = center.z;
            dx = center_x - context->view->eye.x;
            dy = center_y - context->view->eye.y;
            dz = center_z - context->view->eye.z;
            side_z = dx * basis.forward.y - dy * basis.forward.x;
            side_x = dy * basis.forward.z - dz * basis.forward.y;
            side_y = dz * basis.forward.x - dx * basis.forward.z;
            width = ribbon->start_width + (ribbon->end_width - ribbon->start_width) * sample->fraction;
            squared = side_x * side_x + side_y * side_y + side_z * side_z;
            if (squared > 0.0000010000001f)
                width /= Sqrt(squared);
            offset_x = side_x * width;
            offset_y = side_y * width;
            offset_z = side_z * width;
            top_x = center_x + offset_x;
            top_y = center_y + offset_y;
            top_z = center_z + offset_z;
            x = center_x - offset_x;
            y = center_y - offset_y;
            z = center_z - offset_z;
            color = BlendColor(ribbon->start_color, ribbon->end_color, sample->fraction);
            SET_VERTEX(out, u, 0.0f, color, top_x, top_y, top_z);
            SET_VERTEX(out + 1, u, 1.0f, color, x, y, z);
            out += 2;
            u += ribbon->texture_step;
        }
        batch = batch->next;
        if (batch == &trail->batches)
            break;
        sample = batch->samples + batch->first;
    }
        SET_CLEAR_VERTEX(out, 0.0f, 0.0f, x, y, z);
    out++;
    return out - vertices;
}
