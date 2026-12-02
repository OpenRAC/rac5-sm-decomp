/* Retained reconstruction for LEVEL_02.REL [0x033C80, 0x033F7C).
 *
 * The gnu-ee-trial-divpad SN link emitted 712 of 764 bytes. 176 words differ. First
 * difference +0x0.
 *
 * Four GPR arguments, with low-byte capacity. The first packed offset remains fixed if the
 * second is missing. On success, the returned sector index is narrowed to a byte.
 *
 * Recover the inline link fixups and the original 16-byte point and 24-byte edge induction
 * variables before aligning the square-root fallbacks.
 */

typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    char pad00[4];
    Point *points;
    char pad08[12];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x30];
    Point position;
    void *class_info;
} Object;

typedef struct {
    float x, z;
} Direction;

typedef struct {
    Direction first, second, across;
} Edge;

typedef struct {
    char pad00[0x18];
    Path *first;
    Path *second;
    char pad20[8];
    Edge *edges;
    unsigned char edge_index;
    char pad2d;
    unsigned char state;
    char pad2f;
    Object *reference;
} Cursor;

extern char *D_0021BD54;
extern int func_034880(char *cursor, char *position, char *result);
extern float sqrtf(float);

static inline void normalize(Direction *direction)
{
    float length_sq = direction->x * direction->x + direction->z * direction->z;

    if (!(length_sq < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(length_sq);
        direction->x *= scale;
        direction->z *= scale;
    }
}

int func_033C80(Cursor *cursor, Object *object, Edge *edges, unsigned char capacity)
{
    Path *first, *second;
    unsigned int i;

    cursor->edges = edges;
    if (cursor->first == 0)
        return 0;
    cursor->first = (Path *)(D_0021BD54 + (unsigned int)cursor->first);
    if (cursor->second == 0)
        return 0;
    cursor->second = (Path *)(D_0021BD54 + (unsigned int)cursor->second);
    if (cursor->reference != 0) {
        Object *reference = (Object *)(D_0021BD54 + (unsigned int)cursor->reference);
        cursor->reference = reference->class_info != 0 ? reference : 0;
    }

    first = cursor->first;
    second = cursor->second;
    if (first->count != second->count || (unsigned int)capacity + 1 < first->count)
        return 0;

    for (i = 0; i < (unsigned int)first->count - 1; i++) {
        Edge *edge = &edges[i];

        edge->across.x = second->points[i].x - first->points[i].x;
        edge->across.z = second->points[i].z - first->points[i].z;
        edge->first.x = first->points[i + 1].x - first->points[i].x;
        edge->first.z = first->points[i + 1].z - first->points[i].z;
        normalize(&edge->first);
        edge->second.x = second->points[i + 1].x - second->points[i].x;
        edge->second.z = second->points[i + 1].z - second->points[i].z;
        normalize(&edge->second);
    }

    cursor->edge_index = func_034880((char *)cursor, (char *)&object->position, 0);
    cursor->state = 2;
    return 1;
}
