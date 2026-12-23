/* RAC5 role
 * Symbol: func_078F78
 * Name: DrawDomeRings
 * Kind: descriptive
 * Subsystem: Effects / Dome rings
 * Confidence: high
 * Behavior: Writes the vertices of the rings of all dome effects in a list
 *   and returns their number. Each ring becomes a textured square of six
 *   vertices across the axis of its effect, as wide as the ring, with a
 *   transparent first and last vertex. When the ring lies within 0.1 of the
 *   height of the eye the alpha of its color is replaced by a value that
 *   depends on that distance. A ring is skipped when fewer than six vertices
 *   are left.
 * Evidence: The accepted LEVEL_01:0x075998 registers this body together with
 *   LEVEL_01:0x0768A0 for records of 0x1C bytes. The ring fields are those
 *   that LEVEL_01:0x075AC0 updates, and the setup pointer at 0x14 and the
 *   direction at 0x18 are the ones it reads. The name dome comes from that
 *   function.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x078F78; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x078F78 */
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
    float height;
    float heightStep;
    float width;
    unsigned char sinking;
    char pad19[3];
} Ring;

typedef struct RingList RingList;

struct RingList {
    RingList *previous;
    RingList *next;
    Ring *rings;
    unsigned short first;
    unsigned short count;
};

typedef struct {
    unsigned int color;
} Setup;

typedef struct {
    RingList list;
    char pad10[4];
    const Setup *setup;
    Vec3 axis;
    char pad24[0xC];
    Vec3 up;
} Effect;

typedef struct {
    char pad00[0x70];
    Vec3 eye;
} View;

extern float fabsf(float x);
extern unsigned int func_204438(float value) __attribute__((const));

static __inline__ float Abs(float x)
{
    return fabsf(x);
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
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 16 of 520 words differ */ \
        Vertex *first = &(VERTEX);                                       \
                                                                         \
        SET_TEXTURE(*first, S, T);                                       \
        SET_COLOR(first, COLOR, X, Y, Z);                                \
    } while (0)

#define SET_NEXT(VERTEX, S, T, COLOR, X, Y, Z)                           \
    do {                                                                 \
        vertex = &(VERTEX);                                              \
        SET_TEXTURE(VERTEX, S, T);                                       \
        SET_COLOR(vertex, COLOR, X, Y, Z);                               \
    } while (0)

int func_078F78(Vertex *vertices, int capacity, Effect *effect, View **view)
{
    Vertex *out = vertices;
    const Setup *setup = effect->setup;
    Vertex *end = vertices + capacity;
    RingList *list;
    RingList *next;

    for (list = effect->list.next, next = list->next; list != &effect->list; list = next, next = list->next) {
        Ring *ring = list->rings + list->first;
        Ring *last = ring + list->count;

        do {
            unsigned int color = setup->color;
            float distance = Abs(ring->position.y - (*view)->eye.y);
            const Vec3 *axis;
            const Vec3 *up;
            float width;
            float upX, upY, upZ;
            float axisX, axisY, axisZ;
            float x, y, z;
            float rightX, rightY, rightZ;
            float frontX, frontY, frontZ;
            float sideX, sideY, sideZ;
            float stepX, stepY, stepZ;
            float x0, y0, z0;
            float x1, y1, z1;
            float x2, y2, z2;
            float x3, y3, z3;

            if (distance <= 0.1f) {
                float fade = Divide(0.1f, distance);
                unsigned int alpha = func_204438(fade * 255.0f);

                color = (color & 0xFFFFFF) | (alpha << 24);
            }
            if (end - out < 6)
                continue;
            axis = &effect->axis;
            up = &effect->up;
            width = ring->width;
            x = ring->position.x;
            y = ring->position.y;
            z = ring->position.z;
            upX = up->x;
            upY = up->y;
            upZ = up->z;
            axisX = axis->x;
            axisY = axis->y;
            axisZ = axis->z;
            rightX = upY * axisZ - upZ * axisY;
            rightY = upZ * axisX - upX * axisZ;
            rightZ = upX * axisY - upY * axisX;
            frontX = axisY * rightZ - axisZ * rightY;
            frontY = axisZ * rightX - axisX * rightZ;
            frontZ = axisX * rightY - axisY * rightX;
            sideX = width * rightX;
            sideY = width * rightY;
            sideZ = width * rightZ;
            stepX = width * frontX;
            stepY = width * frontY;
            stepZ = width * frontZ;
            x0 = x - sideX - stepX;
            y0 = y - sideY - stepY;
            z0 = z - sideZ - stepZ;
            x1 = x + sideX - stepX;
            y1 = y + sideY - stepY;
            z1 = z + sideZ - stepZ;
            x2 = x - sideX + stepX;
            y2 = y - sideY + stepY;
            z2 = z - sideZ + stepZ;
            x3 = x + sideX + stepX;
            y3 = y + sideY + stepY;
            z3 = z + sideZ + stepZ;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 41 of 520 words differ */
                Vertex *vertex;

                SET_CLEAR(out[0], 0.0f, 0.0f, x0, y0, z0);
                SET_FIRST(out[1], 0.0f, 0.0f, color, x0, y0, z0);
                SET_NEXT(out[2], 0.0f, 1.0f, color, x1, y1, z1);
                SET_NEXT(out[3], 1.0f, 0.0f, color, x2, y2, z2);
                SET_NEXT(out[4], 1.0f, 1.0f, color, x3, y3, z3);
                SET_CLEAR(out[5], 1.0f, 1.0f, x3, y3, z3);
            } while (0);
            out += 6;
        } while (++ring != last);
        list->count = last - (list->rings + list->first);
    }
    return out - vertices;
}
