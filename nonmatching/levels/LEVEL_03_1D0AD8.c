/* USA LEVEL_03.REL:0x1D0AD8. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 400/404 bytes, 77 differing words, first at
 * +0x8. Recover the small inner filter loop and alias-driven reloads of the
 * level object list.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x24];
    int id;
} Model;

typedef struct {
    char pad00[0x24];
    int link;
} State;

typedef struct {
    char pad00[0x24];
    int region;
} Query;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    char pad44[0x10];
    Query *query;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
} Obj;

typedef struct {
    char pad00[0x44];
    Obj *objects;
    unsigned int count;
} Level;

extern Level *D_0021F410;
extern int D_00221E40;
extern int func_084588(int region, Vec3 *pos);

void *func_1D0AD8(Obj *obj, float *distance)
{
    Obj *best = 0;
    float best_distance = 10000.0f;
    Query *query = obj->query;
    unsigned int i;

    for (i = 0; i < D_0021F410->count; i++) {
        Obj *entry = &D_0021F410->objects[i];
        unsigned int kind;
        Vec3 delta;
        float d2;

        if ((entry->flags & 1) == 0)
            continue;
        for (kind = 0; kind < 1; kind++) {
            if (entry->model->id == D_00221E40)
                break;
        }
        if (kind == 1)
            continue;
        if (!func_084588(query->region, &entry->pos))
            continue;
        if (entry->state->link != 0)
            continue;

        delta.x = entry->pos.x - obj->pos.x;
        delta.z = entry->pos.z - obj->pos.z;
        d2 = delta.x * delta.x + delta.z * delta.z;
        if (d2 < best_distance) {
            best = entry;
            best_distance = d2;
        }
    }

    if (distance != 0)
        *distance = best_distance;
    return best;
}
