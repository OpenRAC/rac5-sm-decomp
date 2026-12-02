/* LEVEL_01.REL:0x01E108 clips a varying-radius sweep against an object's mesh. */
typedef struct {
    char padding_00[0x48];
    unsigned short mask;
    char padding_4a[2];
} Polygon;

typedef struct Mesh {
    char padding_00[4];
    int count;
    void *vertices;
    Polygon *polygons;
    char padding_10[0x24];
    float min[3];
    float max[3];
} Mesh;

extern float sqrtf(float);
extern int func_01DB40(float *, float *, const float *, const float *, const float *,
                       float, float, float, float);
extern float func_01DC88(float *, float *, Polygon *, void *, float, float, float);

static inline float dot(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

float func_01E108(const float *start, const float *direction, Mesh *mesh, const float *matrix,
                 unsigned int mask, float length, float radius, float slope)
{
    float dir[3], relative[3], origin[3];
    float scale = sqrtf(dot(matrix, matrix));
    float inv = 1.0f / scale;
    float inv_sq = inv * inv;
    float end_radius = (radius + slope * length) * inv;
    float limit;
    Polygon *p, *end;
    void *vertices;

    radius *= inv;
    if (!func_01DB40(mesh->min, mesh->max, matrix, start, direction, inv_sq,
                     length, radius, end_radius))
        return length;

    limit = length * inv;
    dir[0] = dot(direction, matrix) * inv;
    dir[1] = dot(direction, matrix + 4) * inv;
    dir[2] = dot(direction, matrix + 8) * inv;
    relative[0] = start[0] - matrix[12];
    relative[1] = start[1] - matrix[13];
    relative[2] = start[2] - matrix[14];
    origin[0] = dot(relative, matrix) * inv_sq;
    origin[1] = dot(relative, matrix + 4) * inv_sq;
    origin[2] = dot(relative, matrix + 8) * inv_sq;
    p = mesh->polygons;
    vertices = mesh->vertices;
    end = p + mesh->count;
    for (; p != end; p++) {
        if ((p->mask & mask) == 0) {
            limit = func_01DC88(origin, dir, p, vertices, limit, radius, slope);
            if (limit < 0.00048828125f)
                break;
        }
    }
    return limit * scale;
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 704/792 bytes, 155 differing words, first difference +0x0.
 * Remaining work
 * Recover the geometry temporary lifetimes across the local clipping helpers.
 */
