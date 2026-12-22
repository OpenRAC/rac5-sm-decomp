/* RAC5 role
 * Symbol: func_1BB720
 * Name: PlayHitEffect
 * Kind: inferred
 * Subsystem: Moby / Effects
 * Confidence: medium
 * Behavior: Plays the hit effect of the given kind on a character of the
 *   matching type, at a fixed or at the nearest joint.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1BB720; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1BB720 */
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

extern int D_00241E68[];
extern int D_00221BCC;
extern int D_00221BD0;
extern int func_122598(float *out, float *matrix);
extern void func_1242E8(struct Vec *out, float *matrix, struct Vec *vector);
extern unsigned int func_1BB498(struct Moby *moby, struct Vec point);
extern void func_1BB588(struct Moby *moby, char *joints, unsigned int index, int value);

static inline struct Resource *GetResource(struct Moby *moby)
{
    return moby->model->entries[moby->entry].resource;
}

void func_1BB720(struct Moby *moby, unsigned int kind, struct Vec *point)
{
    float inverse[16];
    struct Vec local;
    unsigned int joint;
    int value;

    if (GetResource(moby)->type != 0x10000006) {
        return;
    }
    value = D_00241E68[kind];
    switch (kind) {
    case 1:
        func_1BB588(moby, GetResource(moby)->joints, D_00221BCC, value);
        break;
    case 2:
        func_122598(inverse, moby->matrix);
        func_1242E8(&local, inverse, point);
        joint = func_1BB498(moby, local);
        func_1BB588(moby, GetResource(moby)->joints, joint, value);
        break;
    case 3:
        func_1BB588(moby, GetResource(moby)->joints, D_00221BD0, value);
        break;
    case 4:
        func_1BB588(moby, GetResource(moby)->joints, D_00221BCC, value);
        break;
    case 0:
    case 5:
        break;
    }
}
