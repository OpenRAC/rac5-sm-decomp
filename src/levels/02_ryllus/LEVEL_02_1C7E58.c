/* RAC5 role
 * Symbol: func_1C7E58
 * Name: PlayHitEffect
 * Kind: inferred
 * Subsystem: Moby / Effects
 * Confidence: medium
 * Behavior: Plays the hit effect of the given kind on a character of the
 *   matching type, at a fixed or at the nearest joint.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1C7E58; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1C7E58 */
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

extern int D_0023F088[];
extern int D_0021DC84;
extern int D_0021DC88;
extern int func_12A4F0(float *out, float *matrix);
extern void func_12C460(struct Vec *out, float *matrix, struct Vec *vector);
extern unsigned int func_1C7BD0(struct Moby *moby, struct Vec point);
extern void func_1C7CC0(struct Moby *moby, char *joints, unsigned int index, int value);

static inline struct Resource *GetResource(struct Moby *moby)
{
    return moby->model->entries[moby->entry].resource;
}

void func_1C7E58(struct Moby *moby, unsigned int kind, struct Vec *point)
{
    float inverse[16];
    struct Vec local;
    unsigned int joint;
    int value;

    if (GetResource(moby)->type != 0x10000006) {
        return;
    }
    value = D_0023F088[kind];
    switch (kind) {
    case 1:
        func_1C7CC0(moby, GetResource(moby)->joints, D_0021DC84, value);
        break;
    case 2:
        func_12A4F0(inverse, moby->matrix);
        func_12C460(&local, inverse, point);
        joint = func_1C7BD0(moby, local);
        func_1C7CC0(moby, GetResource(moby)->joints, joint, value);
        break;
    case 3:
        func_1C7CC0(moby, GetResource(moby)->joints, D_0021DC88, value);
        break;
    case 4:
        func_1C7CC0(moby, GetResource(moby)->joints, D_0021DC84, value);
        break;
    case 0:
    case 5:
        break;
    }
}
