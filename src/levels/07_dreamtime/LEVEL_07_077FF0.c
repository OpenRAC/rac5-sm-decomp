/* RAC5 role
 * Symbol: func_077FF0
 * Name: DrawAxisParticles
 * Kind: descriptive
 * Subsystem: Particles / Drawing
 * Confidence: high
 * Behavior: Writes the vertices of all particles of a list and returns their
 *   number. A list that does not fit is cut to the particles that still fit in
 *   the buffer. Each particle becomes a flat strip along the axis of its
 *   system, 1.2 times its size to both sides, that turns its wide side to the
 *   eye; the first and last vertex are transparent. When the particle lies
 *   within 0.1 of the height of the eye, the alpha of its color is replaced by
 *   a value that depends on that distance.
 * Evidence: An accepted set-up function installs this body as the drawing
 *   callback for records of 0x1C bytes. The list and vertex records are the
 *   same as in the two other drawing callbacks installed there, and the
 *   settings pointer and the axis are read from the system at 0x14 and 0x30.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x077FF0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x077FF0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float s, t, q;
    float pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    Vec3 position;
    char pad0C[8];
    float size;
    char pad18[4];
} Particle;

typedef struct {
    unsigned int color;
} Settings;

typedef struct {
    char pad00[0x14];
    const Settings *settings;
    char pad18[0x18];
    Vec3 axis;
} ParticleSystem;

typedef struct ParticleList ParticleList;

struct ParticleList {
    ParticleList *previous;
    ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
    char pad10[4];
    const ParticleSystem *system;
};

typedef struct {
    char pad00[0x70];
    Vec3 eye;
} View;

extern float fabsf(float x);
extern float sqrtf(float x);
extern unsigned int func_1FF5F0(float value) __attribute__((const));

static __inline__ float Abs(float x)
{
    float result = fabsf(x);

    return result;
}

static __inline__ long IsZero(float value, float tolerance)
{
    unsigned char zero = Abs(value) <= tolerance;

    return zero;
}

static __inline__ float Divide(float a, float b)
{
    return IsZero(b, 0.00001f) ? 0.0f : a / b;
}

/* The three texture coordinates of a vertex; both come packed in one word. */
#define SET_TEXTURE(VERTEX, UV)                                          \
    (VERTEX)->s = ((UV) & 0xFFFF) * (1.0f / 32768.0f);                   \
    (VERTEX)->t = (((UV) >> 16) & 0xFFFF) * (1.0f / 32768.0f);           \
    (VERTEX)->q = 1.0f

/* The four bytes of a color, scaled by one half, and the position. */
#define SET_COLOR(VERTEX, COLOR, X, Y, Z)                                \
    (VERTEX)->red = ((COLOR) & 0xFF) * 0.5f;                             \
    (VERTEX)->green = (((COLOR) & 0xFF00) >> 8) * 0.5f;                  \
    (VERTEX)->blue = (((COLOR) & 0xFF0000) >> 16) * 0.5f;                \
    (VERTEX)->alpha = (((COLOR) & 0xFF000000) >> 24) * 0.5f;             \
    (VERTEX)->x = (X);                                                   \
    (VERTEX)->y = (Y);                                                   \
    (VERTEX)->z = (Z);                                                   \
    (VERTEX)->w = 1.0f

#define SET_VERTEX(VERTEX, UV, COLOR, X, Y, Z)                           \
    do {                                                                 \
        Vertex *vertex = &(VERTEX);                                      \
                                                                         \
        SET_TEXTURE(vertex, UV);                                         \
        SET_COLOR(vertex, COLOR, X, Y, Z);                               \
    } while (0)

int func_077FF0(Vertex *vertices, int capacity, ParticleList *head, View **view)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    const ParticleSystem *system = head->system;
    const Settings *settings = system->settings;
    ParticleList *list;
    ParticleList *next;

    for (list = head->next, next = list->next; list != head; list = next, next = list->next) {
        Particle *particle;
        Particle *last;

        if (list->count * 6 > end - out) {
            list->count = (end - out) / 6;
            if (list->count == 0)
                continue;
        }
        particle = list->particles + list->first;
        last = particle + list->count;
        do {

            unsigned int color = settings->color;
            float distance = Abs(particle->position.y - (*view)->eye.y);
            float length;
            float width;
            float startX, startY, startZ;
            float endX, endY, endZ;
            float alongX, alongY, alongZ;
            float eyeX, eyeY, eyeZ;
            float crossX, crossY, crossZ;
            float square;
            float x, y, z;
            float sideX, sideY, sideZ;
            float x0, y0, z0;
            float x1, y1, z1;
            float x2, y2, z2;
            float x3, y3, z3;
            unsigned int uv0, uv1, uv2, uv3;

            if (distance <= 0.1f) {
                float fade = Divide(0.1f, distance);
                unsigned int alpha = func_1FF5F0(fade * 255.0f);

                color = (color & 0xFFFFFF) | (alpha << 24);
            }
            width = particle->size;
            length = width * 1.2f;
            startX = particle->position.x + system->axis.x * length;
            startY = particle->position.y + system->axis.y * length;
            startZ = particle->position.z + system->axis.z * length;
            endX = particle->position.x + system->axis.x * -length;
            endY = particle->position.y + system->axis.y * -length;
            endZ = particle->position.z + system->axis.z * -length;
            alongX = endX - startX;
            alongY = endY - startY;
            alongZ = endZ - startZ;
            eyeX = (*view)->eye.x - startX;
            eyeY = (*view)->eye.y - startY;
            eyeZ = (*view)->eye.z - startZ;
            crossX = alongY * eyeZ - alongZ * eyeY;
            crossY = alongZ * eyeX - alongX * eyeZ;
            crossZ = alongX * eyeY - alongY * eyeX;
            square = crossX * crossX + crossY * crossY + crossZ * crossZ;
            if (square < 9.999999e-9f) {
                x = 0.0f;
                y = 1.0f;
                z = 0.0f;
            } else {
                float scale = 1.0f / sqrtf(square);

                x = crossX * scale;
                y = crossY * scale;
                z = crossZ * scale;
            }
            sideX = x * particle->size;
            sideY = y * particle->size;
            sideZ = z * particle->size;
            x0 = startX + sideX;
            y0 = startY + sideY;
            z0 = startZ + sideZ;
            x1 = startX - sideX;
            y1 = startY - sideY;
            z1 = startZ - sideZ;
            x2 = endX + sideX;
            y2 = endY + sideY;
            z2 = endZ + sideZ;
            x3 = endX - sideX;
            y3 = endY - sideY;
            z3 = endZ - sideZ;
            uv0 = 0;
            uv1 = 0x80000000;
            uv2 = 0x8000;
            uv3 = 0x80008000;
            if (end - out >= 6) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 51 of 680 words differ */
                    SET_VERTEX(out[0], uv0, 0, x0, y0, z0);
                    SET_VERTEX(out[1], uv0, color, x0, y0, z0);
                    SET_VERTEX(out[2], uv1, color, x1, y1, z1);
                    SET_VERTEX(out[3], uv2, color, x2, y2, z2);
                    SET_VERTEX(out[4], uv3, color, x3, y3, z3);
                    SET_VERTEX(out[5], uv3, 0, x3, y3, z3);
                } while (0);
                out += 6;
            }
        } while (++particle != last);
    }
    return out - vertices;
}
