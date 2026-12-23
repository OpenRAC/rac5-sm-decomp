/* RAC5 role
 * Symbol: func_0E9D70
 * Name: DrawDecals
 * Kind: descriptive
 * Subsystem: Decals / Drawing
 * Confidence: high
 * Behavior: Goes through all decals of a list. Each one ages by a thirtieth
 *   of a second; a decal at the end of its life is replaced by the last one of
 *   its list. After the fade start time the fade amount rises by a fixed step
 *   up to one and lowers the alpha of the color. Every remaining decal that
 *   fits in the buffer becomes six vertices of one textured square, turned in
 *   its plane by the stored sine and cosine. Updates the count of each list
 *   and returns the number of vertices written.
 * Evidence: The accepted LEVEL_01:0x0EA630 registers this body as the
 *   callback of a group with records of 0x4C bytes. The record fields are read
 *   here: position, normal and up vectors, color, size, cosine and sine, life,
 *   fade values, age and alpha byte. Same square builder as LEVEL_01 0x076940.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E9D70, LEVEL_02.REL + 0x0F0D48,
 *   LEVEL_03.REL + 0x0E9430 and 14 more placements of this source; 17 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0E9D70 */
struct Vec3 {
    float x, y, z;
};

struct Vertex {
    float s, t, q;
    float pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
};

struct Decal {
    Vec3 position;
    Vec3 normal;
    Vec3 up;
    unsigned int color;
    float size;
    float cosine;
    float sine;
    float life;
    float fade;
    float fadeStep;
    float fadeStart;
    float age;
    unsigned char alpha;
    char pad49[3];
};

struct DecalList {
    DecalList *previous;
    DecalList *next;
    Decal *decals;
    unsigned short first;
    unsigned short count;
};

extern "C" int func_0E9D70(Vertex *vertices, int capacity, DecalList *head);

template <class T> inline const T &Min(const T &a, const T &b)
{
    return a < b ? a : b;
}

template <class T> inline void Raise(T &value, const T &step, const T &limit)
{
    value = Min(limit, value + step);
}

template <class T> inline T Mix(const T &start, const T &end, float amount)
{
    return (T)((end - start) * amount) + start;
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
    {                                                                    \
        SET_TEXTURE(VERTEX, S, T);                                       \
        SET_COLOR(&(VERTEX), 0, X, Y, Z);                                \
    }

/* The first visible vertex keeps its own pointer. */
#define SET_FIRST(VERTEX, S, T, COLOR, X, Y, Z)                          \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 12 of 560 words differ */ \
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

int func_0E9D70(Vertex *vertices, int capacity, DecalList *head)
{
    Vertex *out = vertices;
    Vertex *end = vertices + capacity;
    DecalList *list;
    DecalList *next;

    for (list = head->next, next = list->next; list != head; list = next, next = list->next) {
        Decal *decal = list->decals + list->first;
        Decal *last = decal + list->count;

        do {
            decal->age += 0.033333335f;
            if (decal->age >= decal->life) {
                last--;
                *decal = *last;
            } else {
                if (decal->age >= decal->fadeStart)
                    Raise(decal->fade, decal->fadeStep, 1.0f);
                decal->color = (decal->color & 0xFFFFFF) | (Mix<unsigned char>(decal->alpha, 0, decal->fade) << 24);
                if (end - out >= 6) {
                    unsigned int color = decal->color;
                    const Vec3 *normal = &decal->normal;
                    const Vec3 *up = &decal->up;
                    float high = decal->size * (decal->cosine + decal->sine);
                    float low = decal->size * (decal->cosine - decal->sine);
                    float normalX = normal->x;
                    float normalY = normal->y;
                    float normalZ = normal->z;
                    float x = decal->position.x;
                    float y = decal->position.y;
                    float z = decal->position.z;
                    float upX = up->x;
                    float upY = up->y;
                    float upZ = up->z;
                    float sideX = upY * normalZ - upZ * normalY;
                    float sideY = upZ * normalX - upX * normalZ;
                    float sideZ = upX * normalY - upY * normalX;
                    float topX = normalY * sideZ - normalZ * sideY;
                    float topY = normalZ * sideX - normalX * sideZ;
                    float topZ = normalX * sideY - normalY * sideX;
                    float highSideX = high * sideX;
                    float highSideY = high * sideY;
                    float highSideZ = high * sideZ;
                    float highTopX = high * topX;
                    float highTopY = high * topY;
                    float highTopZ = high * topZ;
                    float lowSideX = low * sideX;
                    float lowSideY = low * sideY;
                    float lowSideZ = low * sideZ;
                    float lowTopX = low * topX;
                    float lowTopY = low * topY;
                    float lowTopZ = low * topZ;
                    float x0 = x - highSideX - lowTopX;
                    float y0 = y - highSideY - lowTopY;
                    float z0 = z - highSideZ - lowTopZ;
                    float x1 = x + lowSideX - highTopX;
                    float y1 = y + lowSideY - highTopY;
                    float z1 = z + lowSideZ - highTopZ;
                    float x2 = x - lowSideX + highTopX;
                    float y2 = y - lowSideY + highTopY;
                    float z2 = z - lowSideZ + highTopZ;
                    float x3 = x + highSideX + lowTopX;
                    float y3 = y + highSideY + lowTopY;
                    float z3 = z + highSideZ + lowTopZ;

                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 16 of 560 words differ */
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
                decal++;
            }
        } while (decal != last);
        list->count = last - (list->decals + list->first);
    }
    return out - vertices;
}
