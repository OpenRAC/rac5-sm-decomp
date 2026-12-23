/* RAC5 role
 * Symbol: func_077548
 * Name: DrawObjectBeams
 * Kind: descriptive
 * Subsystem: Particles / Drawing
 * Confidence: high
 * Behavior: Writes the vertices of all particles of a list and returns their
 *   number. A list that does not fit is cut to the particles that still fit in
 *   the buffer. A particle that follows its owner is first moved to the owner
 *   position, shifted along the forward axis of the camera and the up axis of
 *   the owner. Each particle becomes a flat strip along the right or the up
 *   axis of the camera that turns its wide side to the eye, with a transparent
 *   first and last vertex.
 * Evidence: The accepted LEVEL_01:0x075998 registers this body for records
 *   of 0x44 bytes with the group at 0x1F60D8, and the accepted
 *   LEVEL_01:0x078008 fills such a record: owner, settings, position, the two
 *   flags at 0x40 and 0x41 and the size at 0x38. The camera fields at 0x40,
 *   0x50, 0x60 and 0x70 are inferred from their use.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x077548, LEVEL_02.REL + 0x07DE30,
 *   LEVEL_03.REL + 0x077338 and 10 more placements of this source; 13 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x077548 */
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
    unsigned int color;
    char pad04[0x10];
    float eyeOffset;
    float upOffset;
} Settings;

typedef struct {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x14];
    Vec3 position;
} Owner;

typedef struct {
    Owner *owner;
    Settings *settings;
    Vec3 position;
    char pad14[0x24];
    float width;
    float length;
    unsigned char follows;
    unsigned char sideways;
    char pad42[2];
} Particle;

typedef struct ParticleList ParticleList;

struct ParticleList {
    ParticleList *previous;
    ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
};

typedef struct {
    char pad00[0x40];
    Vec3 right;
    float pad4C;
    Vec3 up;
    float pad5C;
    Vec3 forward;
    float pad6C;
    Vec3 eye;
} View;

extern float sqrtf(float x);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

/* The three texture coordinates of a vertex. */
#define SET_TEXTURE(VERTEX, S, T)                                        \
    (VERTEX).s = (S);                                                    \
    (VERTEX).t = (T);                                                    \
    (VERTEX).q = 1.0f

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

/* A transparent vertex at the start or the end of the strip. */
#define SET_CLEAR(VERTEX, S, T, X, Y, Z)                                 \
    do {                                                                 \
        SET_TEXTURE(VERTEX, S, T);                                       \
        SET_COLOR(&(VERTEX), 0, X, Y, Z);                                \
    } while (0)

/* The first visible vertex keeps its own pointer. */
#define SET_FIRST(VERTEX, S, T, COLOR, X, Y, Z)                          \
    {                                                                    \
        Vertex *first = &(VERTEX);                                       \
                                                                         \
        SET_TEXTURE(*first, S, T);                                       \
        SET_COLOR(first, COLOR, X, Y, Z);                                \
    }

#define SET_NEXT(VERTEX, S, T, COLOR, X, Y, Z)                           \
    do {                                                                 \
        vertex = &(VERTEX);                                              \
        SET_TEXTURE(VERTEX, S, T);                                       \
        SET_COLOR(vertex, COLOR, X, Y, Z);                               \
    } while (0)

int func_077548(Vertex *vertices, int capacity, ParticleList *head, View **view)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    ParticleList *list;
    ParticleList *next;

    for (list = head->next, next = list->next; list != head; list = next, next = list->next) {
        Particle *first;
        Particle *last;
        Particle *particle;

        if (list->count * 6 > end - out) {
            list->count = (end - out) / 6;
            if (list->count == 0)
                continue;
        }
        first = list->particles + list->first;
        last = first + list->count;
        particle = first;
        do {
            Settings *settings = particle->settings;
            Vec3 axis;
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
            unsigned int color;

            if (particle->follows) {
                Scale(&axis, &(*view)->forward, -settings->eyeOffset);
                Add(&particle->position, &particle->owner->position, &axis);
                AddScaled(&particle->position, &particle->owner->up, settings->upOffset);
            }
            if (particle->sideways)
                Copy(&axis, &(*view)->right);
            else
                Copy(&axis, &(*view)->up);
            startX = particle->position.x + axis.x * particle->length;
            startY = particle->position.y + axis.y * particle->length;
            startZ = particle->position.z + axis.z * particle->length;
            endX = particle->position.x + axis.x * -particle->length;
            endY = particle->position.y + axis.y * -particle->length;
            endZ = particle->position.z + axis.z * -particle->length;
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
            sideX = x * particle->width;
            sideY = y * particle->width;
            sideZ = z * particle->width;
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
            color = settings->color;
            if (end - out >= 6) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 112 of 599 words differ */
                    Vertex *vertex;

                    SET_CLEAR(out[0], 0.0f, 0.0f, x0, y0, z0);
                    SET_FIRST(out[1], 0.0f, 0.0f, color, x0, y0, z0);
                    SET_NEXT(out[2], 0.0f, 1.0f, color, x1, y1, z1);
                    SET_NEXT(out[3], 1.0f, 0.0f, color, x2, y2, z2);
                    SET_NEXT(out[4], 1.0f, 1.0f, color, x3, y3, z3);
                    SET_CLEAR(out[5], 1.0f, 1.0f, x3, y3, z3);
                } while (0);
                out += 6;
            }
        } while (++particle != last);
        list->count = last - first;
        list->first = first - list->particles;
    }
    return out - vertices;
}
