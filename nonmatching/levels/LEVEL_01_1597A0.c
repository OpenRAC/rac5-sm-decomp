/* USA LEVEL_01.REL:0x1597A0, retained C attempt.
 * Initializes the Crab record, scales its axes and attaches or initializes the object.
 * pinned / gnu-ee-trial, -O2 -G0.
 * Linked 1000 of 1008 bytes, 249 differing words, first at +0x4.
 * Reopen with the accepted selector's call contract and an independently verified callback setup form.
 */
typedef struct Crab Crab;
typedef void (*CrabUpdate)(Crab *);

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x14];
    unsigned short point_count;
} Path;

typedef struct {
    char pad_00[0x3C];
    Path *path;
    unsigned int parent;
    float scale;
} CrabConfig;

typedef struct {
    char pad_00[0x28];
    float weight;
    char pad_2C[8];
} ModelPart;

typedef struct {
    char pad_00[4];
    ModelPart *parts;
} Model;

typedef struct {
    unsigned short id;
    unsigned char mode;
    char pad_03;
    Crab *owner;
    float lo[3], hi[3];
    unsigned char wide;
    char pad_21;
    unsigned short flags;
} Span;

typedef struct {
    char pad_00[0x20];
    Span span;
    char pad_44[0x30];
    float table_value;
    float inverse_scale;
    char pad_7C[8];
} CrabState;

typedef struct {
    char pad_00[0xDC];
    CrabUpdate update;
} CrabCallbacks;

typedef struct {
    char pad_00[0x60];
    unsigned char count;
} GroupState;

struct Crab {
    Vec4 right, up, forward, position;
    Model *model;
    unsigned char part_index, mode;
    char pad_46[2];
    CrabCallbacks *callbacks;
    char pad_4C[8];
    CrabConfig *config;
    CrabState *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int state_flags;
};

extern float D_00219E00[][4][4];
extern int D_0021A7F0;
extern unsigned int D_00206D94;
extern void *memset(void *, int, unsigned int);
extern int func_028290(void);
extern void func_0133E8(Span *, Crab *, int, int);
extern int func_02F930(unsigned char *, void *);
extern int func_014058(int, int, int, float);
extern void func_15CA30(Crab *);
extern void func_15C260(Crab *, unsigned char, unsigned char);
extern void func_15A320(Crab *);
extern void func_16F930(char *, char *, int);

static inline void scale_axis(Vec4 *axis, float scale)
{
    axis->x *= scale;
    axis->y *= scale;
    axis->z *= scale;
}

static inline void scale_frame(Crab *crab, const float *scale)
{
    if (*scale != 1.0f) {
        scale_axis(&crab->right, *scale);
        scale_axis(&crab->up, *scale);
        scale_axis(&crab->forward, *scale);
    }
}

static inline int resolve_parent(unsigned int *slot)
{
    unsigned int offset = *slot;
    Crab *parent;

    if (offset == 0)
        return 0;
    parent = (Crab *)(D_00206D94 + offset);
    if (parent->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)parent;
    return 1;
}

int func_1597A0(Crab *crab)
{
    CrabState *state = crab->state;
    CrabConfig *config = crab->config;
    CrabUpdate setup = func_15A320;
    int player_group;

    memset(state, 0, sizeof(*state));
    player_group = func_028290();
    state->table_value = D_00219E00[D_0021A7F0 - 1][player_group][0];
    state->inverse_scale = 1.0f / config->scale;
    scale_frame(crab, &crab->config->scale);
    crab->flags |= 0x1000;
    func_0133E8(&state->span, crab, 1, 0x10);
    scale_frame(crab, &crab->state->inverse_scale);

    if (crab->mode >= 3 || func_02F930((unsigned char *)config, crab) != 1)
        return 0;
    if (config->path != 0) {
        if (config->path->point_count < 2)
            return 0;
    } else if (crab->mode == 1) {
        return 0;
    }

    crab->callbacks->update = func_15CA30;
    crab->model->parts[crab->part_index].weight = 0.3f;
    if (crab->mode != 2 && !func_014058((int)&crab->position, 0, 1, 2.0f))
        return 0;

    crab->state_flags = (crab->state_flags & 0xFFF0FFFFu) | 0x20000u;
    func_15C260(crab, 0xFF, crab->mode);
    scale_frame(crab, &crab->config->scale);
    if (resolve_parent(&config->parent)) {
        Crab *parent = (Crab *)config->parent;
        GroupState *group = (GroupState *)parent->state;

        if (group->count < 12)
            func_16F930((char *)parent, (char *)crab, (int)setup);
    } else if (setup != 0) {
        setup(crab);
    }
    return 1;
}
