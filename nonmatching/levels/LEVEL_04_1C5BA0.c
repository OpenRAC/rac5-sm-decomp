/* USA LEVEL_04.REL 0x1C5BA0, 400 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 372/400 bytes, 93 differing words, first word +0x0.
 * Recover the search-loop cursors and local lifetimes using the two call paths in func_01C068.
 */
typedef struct {
    char pad00[0x20];
    unsigned int type;
    char pad24[0x10];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Model;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[4];
    Model *model;
    unsigned char index;
} Obj;

extern unsigned int func_01C068(Obj **out, int capacity, float *position,
                                int a, int b, int c, int d, float range);

Obj *func_1C5BA0(Obj *obj, unsigned int type, int nearest, float range)
{
    Obj *hits[32];
    float position[3];
    unsigned int count;
    unsigned int i;

    position[0] = obj->position[0];
    position[1] = obj->position[1];
    position[2] = obj->position[2];
    count = func_01C068(hits, 32, position, 0xA9, 0x81, 0x10, 0, range);
    if (!count)
        return 0;

    if (nearest) {
        Obj *best = 0;
        float best_distance = 1.0e30f;
        for (i = 0; i < count; ++i) {
            Obj *hit = hits[i];
            if (hit->model->entries[hit->index].type == type) {
                float x = obj->position[0] - hit->position[0];
                float y = obj->position[1] - hit->position[1];
                float z = obj->position[2] - hit->position[2];
                float distance = x * x + y * y + z * z;
                if (distance < best_distance) {
                    best = hit;
                    best_distance = distance;
                }
            }
        }
        return best;
    }

    for (i = 0; i < count; ++i) {
        Obj *hit = hits[i];
        if (hit->model->entries[hit->index].type == type)
            return hit;
    }
    return 0;
}
