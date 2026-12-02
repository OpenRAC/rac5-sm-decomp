/* USA LEVEL_01.REL:0x072A00, 1840-byte candidate.
 * GNU EE division-padding and block-move route at -O2 -G0 links 1808 bytes
 * at 17 reviewed placements. First differing word +0x00. The ring keeps
 * the original vertex fields that are copied without being initialized here.
 * Retry on the source representation of the unused slope results and the
 * original four 48-byte vertex copies.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v;
    unsigned char preserved08[8];
    float color[4];
    Vec3 position;
    unsigned char preserved2C[4];
} Vertex;

typedef struct {
    Vertex vertices[3];
} Triangle;

typedef struct {
    unsigned short span, height;
    unsigned short outside_color, inside_color;
    unsigned int segments;
    unsigned int material;
} Ring;

typedef struct {
    float position[4];
    unsigned short count;
    unsigned char preserved12[2];
    unsigned int material;
    void *centers;
    Triangle *triangles;
} DrawRecord;

extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);
extern void *func_08FED0(unsigned int);
extern int func_08FF10(int);
extern void func_08FF60(void *, Triangle *, unsigned int);
extern void func_08F380(void *, int, unsigned char, unsigned char, unsigned char);

static __inline__ void set_color(float *out, unsigned short color)
{
    out[0] = (float)(color & 15) * 16.0f;
    out[1] = (float)((color >> 4) & 15) * 16.0f;
    out[2] = (float)((color >> 8) & 15) * 16.0f;
    out[3] = (float)(color >> 12) * 8.0f;
}

void func_072A00(float outside_radius, float inside_radius, float height,
                 const Ring *ring, void *transform, unsigned short u_offset,
                 unsigned short v_offset, unsigned int material)
{
    float span = ring->span;
    float base_u = (float)u_offset * 0.00048828125f;
    float base_v = (float)v_offset * 0.00048828125f;
    float outer_v = (float)ring->height * 0.00048828125f;
    unsigned int count = ring->segments;
    unsigned int triangles_count = count * 2;
    DrawRecord *draw = (DrawRecord *)func_08FED0(sizeof(*draw));
    void *centers = func_08FED0(count * 32);
    Triangle *triangles = (Triangle *)func_08FF10(triangles_count * sizeof(*triangles));
    unsigned int i;

    if (!draw || !centers || !triangles)
        return;

    for (i = 0; i < ring->segments; i++) {
        Triangle *even = &triangles[2 * i];
        Triangle *odd = &even[1];
        Triangle *previous_even = &triangles[(2 * i + triangles_count - 2) % triangles_count];
        Triangle *previous_odd = &triangles[(2 * i + triangles_count - 1) % triangles_count];
        Vertex *outside = &even->vertices[0];
        Vertex *inside = &even->vertices[1];
        float angle = ((float)i / (float)ring->segments) * 6.2831855f;
        float x = cosf(angle);
        float z = sinf(angle);
        float slope = (inside_radius - outside_radius) / height;
        float radial_squared = 1.0f / (slope * slope + 1.0f);
        float u = base_u + (span * (float)i) / (float)ring->segments;

        /* Retail evaluates both roots although their results never leave the stack. */
        (void)sqrtf(radial_squared);
        (void)sqrtf(1.0f - radial_squared);

        outside->u = u;
        outside->v = base_v + outer_v;
        outside->position.y = 0.0f;
        set_color(outside->color, ring->outside_color);
        outside->position.x = outside_radius * x;
        outside->position.z = outside_radius * z;
        inside->u = u;
        inside->v = base_v;
        set_color(inside->color, ring->inside_color);
        inside->position.y = height;
        inside->position.x = inside_radius * x;
        inside->position.z = inside_radius * z;

        odd->vertices[2] = *inside;
        previous_odd->vertices[0] = *inside;
        previous_odd->vertices[1] = *outside;
        previous_even->vertices[2] = *outside;
        if (previous_odd == &triangles[triangles_count - 1]) {
            previous_odd->vertices[0].u += 1.0f;
            previous_odd->vertices[1].u += 1.0f;
            previous_even->vertices[2].u += 1.0f;
        }
    }

    func_08FF60(centers, triangles, triangles_count);
    draw->material = material ? material : ring->material;
    draw->position[0] = triangles[0].vertices[0].position.x;
    draw->position[1] = triangles[0].vertices[0].position.y;
    draw->count = triangles_count;
    draw->triangles = triangles;
    draw->position[2] = triangles[0].vertices[0].position.z;
    draw->centers = centers;
    draw->position[3] = 1.0f;
    func_08F380(transform, (int)draw, 0, 0, 0xFF);
}
