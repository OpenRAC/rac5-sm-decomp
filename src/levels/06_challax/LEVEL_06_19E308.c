/* RAC5 role
 * Symbol: func_19E308
 * Name: PlayHitEffect
 * Kind: inferred
 * Subsystem: Moby / Effects
 * Confidence: medium
 * Behavior: Plays the hit effect of the given kind on a character of the
 *   matching type, at a fixed or at the nearest joint.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x19E308; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x19E308 */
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

extern int D_00214A88[];
extern int D_001F7BEC;
extern int D_001F7BF0;
extern int func_11A8C0(float *out, float *matrix);
extern void func_11C610(struct Vec *out, float *matrix, struct Vec *vector);
extern unsigned int func_19E080(struct Moby *moby, struct Vec point);
extern void func_19E170(struct Moby *moby, char *joints, unsigned int index, int value);

static inline struct Resource *GetResource(struct Moby *moby)
{
    return moby->model->entries[moby->entry].resource;
}

void func_19E308(struct Moby *moby, unsigned int kind, struct Vec *point)
{
    float inverse[16];
    struct Vec local;
    unsigned int joint;
    int value;

    if (GetResource(moby)->type != 0x10000006) {
        return;
    }
    value = D_00214A88[kind];
    switch (kind) {
    case 1:
        func_19E170(moby, GetResource(moby)->joints, D_001F7BEC, value);
        break;
    case 2:
        func_11A8C0(inverse, moby->matrix);
        func_11C610(&local, inverse, point);
        joint = func_19E080(moby, local);
        func_19E170(moby, GetResource(moby)->joints, joint, value);
        break;
    case 3:
        func_19E170(moby, GetResource(moby)->joints, D_001F7BF0, value);
        break;
    case 4:
        func_19E170(moby, GetResource(moby)->joints, D_001F7BEC, value);
        break;
    case 0:
    case 5:
        break;
    }
}
