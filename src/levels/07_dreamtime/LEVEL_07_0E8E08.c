/* RAC5 role
 * Symbol: func_0E8E08
 * Name: BuildSurfaceParticleQuads
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Vertex callback of a particle type whose particles lie flat on a
 *   surface. For every particle of the group it lowers the alpha while the
 *   remaining life is below the fade time, builds two directions across the
 *   stored surface normal, and writes one turned square of six vertices, the
 *   first and last being degenerate. Particles that no longer fit in the
 *   buffer are skipped, and the number of vertices written is returned.
 * Evidence: LEVEL_01:0x0E8118 registers this function as the callback of a
 *   sprite type. LEVEL_01:0x0E8450 and LEVEL_01:0x0E7690 emit the particles
 *   with a position, a normal, sizes, life, grow and fade times. D_0022A868
 *   holds the axis that is crossed with the normal; the names of the fields
 *   are inferred from their use.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0E8E08; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0E8E08 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    Vec3 position;
    Vec3 normal;
    unsigned int color;
    float size;
    float cosine;
    float sine;
    char pad28[4];
    float fadeRate;
    unsigned int life;
    unsigned int fadeTime;
    char pad38[4];
} Particle;

typedef struct Group {
    struct Group *prev;
    struct Group *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Group;

extern Vec3 D_0022A868;

static __inline__ void Vec3_Cross(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

#define SET_VERTEX(vertex, tu, tv, red, green, blue, alpha, px, py, pz) \
    do { \
        Vertex *dst = (vertex); \
 \
        dst->u = (tu); \
        dst->v = (tv); \
        dst->q = 1.0f; \
        dst->r = (red); \
        dst->g = (green); \
        dst->b = (blue); \
        dst->a = (alpha); \
        dst->x = (px); \
        dst->y = (py); \
        dst->z = (pz); \
        dst->w = 1.0f; \
    } while (0)

#define RED(color) ((float)((color) & 0xFF) * 0.5f)
#define GREEN(color) ((float)(((color) & 0xFF00) >> 8) * 0.5f)
#define BLUE(color) ((float)(((color) & 0xFF0000) >> 16) * 0.5f)
#define ALPHA(color) ((float)(((color) & 0xFF000000) >> 24) * 0.5f)

int func_0E8E08(Vertex *vertices, int capacity, Group *group)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + capacity;
    Group *node;
    Group *next;

    for (node = group->next, next = node->next; node != group; node = next, next = node->next) {
        Particle *particle = node->particles + node->first;
        Particle *end = particle + node->count;

        do {
            if (particle->life < particle->fadeTime) {
                int alpha = particle->life * particle->fadeRate;

                particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
            }
            if (limit - out >= 6) {
                const Vec3 *normal = &particle->normal;
                float nx = normal->x;
                float ny = normal->y;
                float nz = normal->z;
                float x = particle->position.x;
                float y = particle->position.y;
                float z = particle->position.z;
                unsigned int color = particle->color;
                float axisY = D_0022A868.y;
                float axisX = D_0022A868.x;
                float axisZ = D_0022A868.z;
                float sideX = axisY * nz - axisZ * ny;
                float sideY = axisZ * nx - axisX * nz;
                float sideZ = axisX * ny - axisY * nx;
                float upX = ny * sideZ - nz * sideY;
                float upY = nz * sideX - nx * sideZ;
                float upZ = nx * sideY - ny * sideX;
                float far = particle->size * (particle->cosine + particle->sine);
                float near = particle->size * (particle->cosine - particle->sine);
                float sideFarX = far * sideX;
                float sideFarY = far * sideY;
                float sideFarZ = far * sideZ;
                float sideNearX = near * sideX;
                float sideNearY = near * sideY;
                float sideNearZ = near * sideZ;
                float upFarX = far * upX;
                float upFarY = far * upY;
                float upFarZ = far * upZ;
                float upNearX = near * upX;
                float upNearY = near * upY;
                float upNearZ = near * upZ;
                float x0 = x - sideFarX - upNearX;
                float y0 = y - sideFarY - upNearY;
                float z0 = z - sideFarZ - upNearZ;
                float x1 = x + sideNearX - upFarX;
                float y1 = y + sideNearY - upFarY;
                float z1 = z + sideNearZ - upFarZ;
                float x2 = x - sideNearX + upFarX;
                float y2 = y - sideNearY + upFarY;
                float z2 = z - sideNearZ + upFarZ;
                float x3 = x + sideFarX + upNearX;
                float y3 = y + sideFarY + upNearY;
                float z3 = z + sideFarZ + upNearZ;

                Vertex *vertex = out;

                SET_VERTEX(&vertex[0], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, x0, y0, z0);
                SET_VERTEX(&vertex[1], 0.0f, 0.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), x0, y0, z0);
                SET_VERTEX(&vertex[2], 0.0f, 1.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), x1, y1, z1);
                SET_VERTEX(&vertex[3], 1.0f, 0.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), x2, y2, z2);
                SET_VERTEX(&vertex[4], 1.0f, 1.0f, RED(color), GREEN(color), BLUE(color), ALPHA(color), x3, y3, z3);
                SET_VERTEX(&vertex[5], 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, x3, y3, z3);
                out += 6;
            }
            particle++;
        } while (particle != end);
    }
    return out - vertices;
}
