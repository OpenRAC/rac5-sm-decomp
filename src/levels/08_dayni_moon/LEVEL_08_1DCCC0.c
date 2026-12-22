/* RAC5 role
 * Symbol: func_1DCCC0
 * Name: PlayHitEffect
 * Kind: inferred
 * Subsystem: Moby / Effects
 * Confidence: medium
 * Behavior: Plays the hit effect of the given kind on a character of the
 *   matching type, at a fixed or at the nearest joint.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1DCCC0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1DCCC0 */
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

extern int D_002742C8[];
extern int D_0025239C;
extern int D_002523A0;
extern int func_1354E8(float *out, float *matrix);
extern void func_137390(struct Vec *out, float *matrix, struct Vec *vector);
extern unsigned int func_1DCA38(struct Moby *moby, struct Vec point);
extern void func_1DCB28(struct Moby *moby, char *joints, unsigned int index, int value);

static inline struct Resource *GetResource(struct Moby *moby)
{
    return moby->model->entries[moby->entry].resource;
}

void func_1DCCC0(struct Moby *moby, unsigned int kind, struct Vec *point)
{
    float inverse[16];
    struct Vec local;
    unsigned int joint;
    int value;

    if (GetResource(moby)->type != 0x10000006) {
        return;
    }
    value = D_002742C8[kind];
    switch (kind) {
    case 1:
        func_1DCB28(moby, GetResource(moby)->joints, D_0025239C, value);
        break;
    case 2:
        func_1354E8(inverse, moby->matrix);
        func_137390(&local, inverse, point);
        joint = func_1DCA38(moby, local);
        func_1DCB28(moby, GetResource(moby)->joints, joint, value);
        break;
    case 3:
        func_1DCB28(moby, GetResource(moby)->joints, D_002523A0, value);
        break;
    case 4:
        func_1DCB28(moby, GetResource(moby)->joints, D_0025239C, value);
        break;
    case 0:
    case 5:
        break;
    }
}
