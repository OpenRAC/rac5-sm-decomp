/* RAC5 role
 * Symbol: func_1A4470
 * Name: PlayHitEffect
 * Kind: inferred
 * Subsystem: Moby / Effects
 * Confidence: medium
 * Behavior: Plays the hit effect of the given kind on a character of the
 *   matching type, at a fixed or at the nearest joint.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1A4470; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1A4470 */
struct Vec {
    float x;
    float y;
    float z;
    float w;
};

struct Resource {
    char pad00[4];
    int type;
    char pad08[0x14];
    char *joints;
};

struct Entry {
    char pad00[4];
    struct Resource *resource;
    char pad08[0x2C];
};

struct Model {
    char pad00[4];
    struct Entry *entries;
};

struct Moby {
    float matrix[16];
    struct Model *model;
    unsigned char entry;
};

extern int D_00213DA8[];
extern int D_001F7CCC;
extern int D_001F7CD0;
extern int func_11FF20(float *out, float *matrix);
extern void func_121BA8(struct Vec *out, float *matrix, struct Vec *vector);
extern unsigned int func_1A41E8(struct Moby *moby, struct Vec point);
extern void func_1A42D8(struct Moby *moby, char *joints, unsigned int index, int value);

static inline struct Resource *GetResource(struct Moby *moby)
{
    return moby->model->entries[moby->entry].resource;
}

void func_1A4470(struct Moby *moby, unsigned int kind, struct Vec *point)
{
    float inverse[16];
    struct Vec local;
    unsigned int joint;
    int value;

    if (GetResource(moby)->type != 0x10000006) {
        return;
    }
    value = D_00213DA8[kind];
    switch (kind) {
    case 1:
        func_1A42D8(moby, GetResource(moby)->joints, D_001F7CCC, value);
        break;
    case 2:
        func_11FF20(inverse, moby->matrix);
        func_121BA8(&local, inverse, point);
        joint = func_1A41E8(moby, local);
        func_1A42D8(moby, GetResource(moby)->joints, joint, value);
        break;
    case 3:
        func_1A42D8(moby, GetResource(moby)->joints, D_001F7CD0, value);
        break;
    case 4:
        func_1A42D8(moby, GetResource(moby)->joints, D_001F7CCC, value);
        break;
    case 0:
    case 5:
        break;
    }
}
