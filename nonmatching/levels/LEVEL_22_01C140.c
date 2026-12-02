/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_22.REL:01C140 552/648 B, 157 different words, first +0x0.
 * LEVEL_23.REL:01EE58 552/648 B, 159 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Find independent ownership evidence for the trailing stack-restore word before any promotion and recover the original candidate-loop frame.
 */

typedef struct Object Object;
typedef struct Mesh Mesh;
typedef struct Shape Shape;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short index, flags;
} HitPart;

typedef struct {
    Vec3 position;
    HitPart part;
    Object *object;
    unsigned int kind;
} Hit;

typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad00[0x0C];
    ShapeList *shapeList;
    char pad10[4];
    Mesh *mesh;
    char pad18[0x1C];
} ClassEntry;

typedef struct {
    char pad00[4];
    ClassEntry *entries;
    Mesh *mesh;
} ClassTable;

struct Object {
    char pad00[0x40];
    ClassTable *classes;
    unsigned char index;
};

typedef struct {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Object *object;
} Candidate;

typedef struct { char fields[0x68]; } CandidatePool;

extern Mesh *D_00165D7C;
extern CandidatePool D_001812F8[2];
extern Candidate **D_001813C8;
extern int func_0F0A80(float *, Hit *, HitPart *, const Vec3 *, const Vec3 *, Mesh *, int, float);
extern int func_086C78(Candidate **, CandidatePool *, const Vec3 *, const Vec3 *,
                       unsigned int, unsigned int, float);
extern int func_01BC80(float *, Hit *, const Vec3 *, const Vec3 *, Shape *, int, Object *, float);

int func_01C140(float *fraction, Hit *hit, const Vec3 *origin, const Vec3 *direction,
                unsigned int mask, unsigned int filter, const Object *skip, float length)
{
    CandidatePool *pool;
    Candidate **next, **end;
    Candidate *candidate;
    Object *object;
    Mesh *mesh;
    ShapeList *shapes;
    ClassEntry *entry;
    float nearest = length;
    int found = 0;

    if (func_0F0A80(&nearest, hit, &hit->part, origin, direction, D_00165D7C, 0, length)) {
        found = 1;
        hit->kind = 1;
    }

    end = D_001813C8;
    for (pool = D_001812F8; pool != D_001812F8 + 2; ++pool)
        end += func_086C78(end, pool, origin, direction, mask, filter, length);

    for (next = D_001813C8; next != end; ++next) {
        candidate = *next;
        object = candidate->object;
        if (candidate->kind == 2 && object == skip)
            continue;

        mesh = 0;
        shapes = 0;
        switch (candidate->kind) {
        case 2:
            entry = &object->classes->entries[object->index];
            mesh = entry->mesh;
            shapes = entry->shapeList;
            break;
        case 3:
        case 4:
            mesh = object->classes->mesh;
            break;
        }
        if (mesh) {
            if (func_0F0A80(&nearest, hit, &hit->part, origin, direction, mesh, 0, length)) {
                found = 1;
                hit->kind = candidate->kind;
                hit->object = candidate->object;
            }
        } else if (shapes) {
            if (func_01BC80(&nearest, hit, origin, direction, shapes->shapes,
                            shapes->count, object, length)) {
                found = 1;
                hit->kind = candidate->kind;
                hit->part.index = 0;
                hit->object = candidate->object;
                hit->part.flags = 0;
            }
        }
    }
    if (found)
        *fraction = nearest;
    return found;
}
