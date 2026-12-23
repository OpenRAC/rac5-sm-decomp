/* RAC5 role
 * Symbol: func_183588
 * Name: DrawRailSparkSquares
 * Kind: descriptive
 * Subsystem: Objects / Rail spark
 * Confidence: medium
 * Behavior: Draw callback of the shared particle list of the rail sparks.
 *   For every entry it writes six strip vertices that form a flat square of 6
 *   by 6 units around the owner object at the height the entry points to, with
 *   a fixed orange color and a random opacity, and marks the entry as drawn.
 *   An entry that is still marked from the last time is removed and its owner
 *   is told so. Groups that do not fit into the room left are cut. The result
 *   is the number of vertices written.
 * Evidence: LEVEL_09_182B70 (Lvl09Spark::activate) registers this function
 *   as the callback of the handle at 0x1F254C with a record size of 0x10. The
 *   first word of an entry is used as an object with its position at 0x30, the
 *   first and last vertex have no color and repeat their neighbour, which
 *   joins the squares of one strip. The exact picture of the texture is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x183588; one complete USA placement
 */

/* LEVEL_09.REL:0x183588 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float u;
    float v;
    float w;
    float pad0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float q;
} Vertex;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Object;

typedef struct {
    Object *object;
    unsigned char *removed;
    unsigned char *drawn;
    float *height;
} Particle;

typedef struct Group {
    struct Group *previous;
    struct Group *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Group;

extern int rand(void);

static inline int RandomIndex(int count)
{
    int value = rand();

    return value % count;
}

static inline int RandomInt(int low, int high)
{
    return RandomIndex(high - low) + low;
}

static inline void SetTexture(Vertex *vertex, float u, float v)
{
    vertex->u = u;
    vertex->v = v;
    vertex->w = 1.0f;
}

static inline void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->r = (color & 0xFF) * 0.5f;
    vertex->g = ((color & 0xFF00) >> 8) * 0.5f;
    vertex->b = ((color & 0xFF0000) >> 16) * 0.5f;
    vertex->a = ((color & 0xFF000000) >> 24) * 0.5f;
}

int func_183588(Vertex *vertices, int room, Group *list)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + room;
    Group *group;

    for (group = list->next; group != list; group = group->next) {
        Particle *first;
        Particle *particle;
        Particle *end;
        int left = limit - vertex;

        if (left < group->count * 6) {
            group->count = left / 6;
            if (group->count == 0)
                continue;
        }
        first = group->particles + group->first;
        end = first + group->count;
        particle = first;
        while (particle != end) {
            if (*particle->drawn) {
                *particle->removed = 1;
                *particle = *--end;
            } else {
                Vertex *corner;
                unsigned int color = (RandomInt(0, 51) << 24) | 0x552085E3;
                Vec3 *position = &particle->object->position;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 84 of 473 words differ */
                    vertex[0].u = 0.0f;
                    vertex[0].v = 0.0f;
                    vertex[0].w = 1.0f;
                    vertex[0].r = 0.0f;
                    vertex[0].g = 0.0f;
                    vertex[0].b = 0.0f;
                    vertex[0].a = 0.0f;
                    vertex[0].x = position->x - 3.0f;
                    vertex[0].y = *particle->height;
                    vertex[0].z = position->z - 3.0f;
                    vertex[0].q = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 31 of 473 words differ */
                    SetTexture(&vertex[1], 0.0f, 0.0f);
                    corner = &vertex[1];
                    SetColor(corner, color);
                    corner->x = position->x - 3.0f;
                    corner->y = *particle->height;
                    corner->z = position->z - 3.0f;
                    corner->q = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 37 of 473 words differ */
                    corner = &vertex[2];
                    vertex[2].u = 1.0f;
                    vertex[2].v = 0.0f;
                    vertex[2].w = 1.0f;
                    SetColor(corner, color);
                    corner->x = position->x - 3.0f;
                    corner->y = *particle->height;
                    corner->z = position->z + 3.0f;
                    corner->q = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                    corner = &vertex[3];
                    vertex[3].u = 0.0f;
                    vertex[3].v = 1.0f;
                    vertex[3].w = 1.0f;
                    SetColor(corner, color);
                    corner->x = position->x + 3.0f;
                    corner->y = *particle->height;
                    corner->z = position->z - 3.0f;
                    corner->q = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 107 of 473 words differ */
                    corner = &vertex[4];
                    vertex[4].u = 1.0f;
                    vertex[4].v = 1.0f;
                    vertex[4].w = 1.0f;
                    SetColor(corner, color);
                    corner->x = position->x + 3.0f;
                    corner->y = *particle->height;
                    corner->z = position->z + 3.0f;
                    corner->q = 1.0f;
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 22 of 473 words differ */
                    vertex[5].u = 1.0f;
                    vertex[5].v = 1.0f;
                    vertex[5].w = 1.0f;
                    vertex[5].r = 0.0f;
                    vertex[5].g = 0.0f;
                    vertex[5].b = 0.0f;
                    vertex[5].a = 0.0f;
                    vertex[5].x = position->x + 3.0f;
                    vertex[5].y = *particle->height;
                    vertex[5].z = position->z + 3.0f;
                    vertex[5].q = 1.0f;
                } while (0);
                *particle->drawn = 1;
                vertex += 6;
                particle++;
            }
        }
        group->count = end - first;
    }
    return vertex - vertices;
}
