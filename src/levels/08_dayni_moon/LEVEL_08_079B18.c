/* RAC5 role
 * Symbol: func_079B18
 * Name: DrawTexturedBand
 * Kind: descriptive
 * Subsystem: Effects / Drawing
 * Confidence: high
 * Behavior: Builds and submits a textured band between two circles, two
 *   triangles per segment. The band record gives the segment count, the
 *   texture repeat, the texture height, the colour of each edge as four 4-bit
 *   fields and the default material; the caller gives the transform, the two
 *   radii, the height, the texture offset and an optional material. The
 *   texture coordinate of the last triangle is continued past the seam so that
 *   it does not wrap back.
 * Evidence: func_097DF0 and func_097E30 return the memory for the draw
 *   record, the triangle centers and the triangles; func_097E80 fills the
 *   centers and func_0972A0 submits the record. The vertex positions come from
 *   cosf and sinf of the segment angle times the radii.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x079B18; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x079B18 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;

typedef struct {
    float u, v;
    char pad08[8];
    float color[4];
    Vec3 pos;
    char pad2C[4];
} Vertex;

typedef struct { Vertex v[3]; } Triangle;

typedef struct {
    u16 repeat;
    u16 height;
    u16 low_color;
    u16 high_color;
    u32 segments;
    u32 material;
} Band;

typedef struct {
    float pos[4];
    u16 count;
    char pad12[2];
    u32 material;
    void *centers;
    Triangle *triangles;
} DrawRecord;

extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);
extern void *func_097DF0(u32 size);
extern void *func_097E30(int size);
extern void func_097E80(void *centers, Triangle *triangles, u32 count);
extern void func_0972A0(void *transform, DrawRecord *draw, u8 a, u8 b, u8 c);

static inline void SetColor(float *out, u16 color)
{
    out[0] = (float)(color & 15) * 16.0f;
    out[1] = (float)((color >> 4) & 15) * 16.0f;
    out[2] = (float)((color >> 8) & 15) * 16.0f;
    out[3] = (float)(color >> 12) * 8.0f;
}

void func_079B18(Band *band, void *transform, float low_radius, float high_radius, float height,
                 u16 u_offset, u16 v_offset, u32 material)
{
    float base_u = (float)u_offset * 0.00048828125f;
    float base_v = (float)v_offset * 0.00048828125f;
    float repeat = band->repeat;
    float size_v = (float)band->height * 0.00048828125f;
    u32 segments = band->segments;
    u32 limit;
    int count = segments * 2;
    DrawRecord *draw;
    void *centers;
    Triangle *triangles;
    Triangle *last;
    u32 i;

    limit = count;
    draw = (DrawRecord *)func_097DF0(sizeof(DrawRecord));
    centers = func_097DF0(segments * 32);
    triangles = (Triangle *)func_097E30(count * sizeof(Triangle));
    if (!draw || !centers || !triangles)
        return;

    last = triangles + count - 1;
    for (i = 0; i < band->segments; i++) {
        Triangle *tri = &triangles[i * 2];
        Triangle *odd = &triangles[(i * 2 + limit - 1) % limit];
        Triangle *even = &triangles[(i * 2 + limit - 2) % limit];
        Vertex *low;
        Vertex *high;
        float angle = (float)i / (float)band->segments * 6.2831855f;
        float side[2];
        Vec3 normal;
        float slope;
        float square;
        float u;

        side[0] = cosf(angle);
        side[1] = sinf(angle);
        slope = (high_radius - low_radius) / height;
        slope *= slope;
        square = 1.0f / (slope + 1.0f);
        slope = sqrtf(square);
        normal.y = -sqrtf(1.0f - square);
        normal.x = slope * side[0];
        normal.z = slope * side[1];
        low = &tri->v[0];
        high = &tri->v[1];
        u = base_u + repeat * (float)i / (float)band->segments;

        low->u = u;
        low->v = base_v + size_v;
        SetColor(low->color, band->low_color);
        low->pos.y = 0.0f;
        low->pos.x = low_radius * side[0];
        low->pos.z = low_radius * side[1];

        high->u = u;
        high->v = base_v;
        SetColor(high->color, band->high_color);
        high->pos.y = height;
        high->pos.x = high_radius * side[0];
        high->pos.z = high_radius * side[1];

        triangles[i * 2 + 1].v[2] = *high;
        odd->v[0] = *high;
        odd->v[1] = *low;
        even->v[2] = *low;
        if (odd == last) {
            odd->v[0].u += 1.0f;
            odd->v[1].u += 1.0f;
            even->v[2].u += 1.0f;
        }
    }

    func_097E80(centers, triangles, count);
    if (material)
        draw->material = material;
    else
        draw->material = band->material;
    draw->pos[0] = triangles[0].v[0].pos.x;
    draw->pos[1] = triangles[0].v[0].pos.y;
    draw->pos[2] = triangles[0].v[0].pos.z;
    draw->pos[3] = 1.0f;
    draw->count = count;
    draw->triangles = triangles;
    draw->centers = centers;

    func_0972A0(transform, draw, 0, 0, 0xFF);
}
