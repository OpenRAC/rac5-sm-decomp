/* USA LEVEL_01.REL:0x18AFA0.
 *
 * Update the HelpManager timers and trigger messages, including the
 * retail low-bit updates and counter thresholds. The pinned route links
 * 1624 bytes for the 1584-byte body, with 381 differing words from +0x0.
 * Recover the original flag lvalues and the trigger-chain block layout.
 */
typedef struct {
    char pad00[0x24];
    unsigned int id;
} ItemModel;

typedef struct Item {
    char pad00[0x40];
    ItemModel *model;
    char pad44[1];
    unsigned char kind;
    char pad46[0x1E];
    unsigned int flags;
} Item;

typedef struct {
    void *trigger0;
    Item *target;
    void *trigger2;
    void *trigger3;
    void *trigger4;
    void *trigger5;
    void *trigger6;
    Item *tracked;
    void *trigger8;
    void *trigger9;
} Config;

typedef struct {
    unsigned int count0;
    unsigned int count1;
    unsigned int count2;
    unsigned int count3;
    unsigned int count5;
    unsigned int count6;
    unsigned int timeout;
    float elapsed;
    Item *watched;
    unsigned int flags;
} State;

typedef struct {
    char pad00[0x54];
    Config *config;
    State *state;
} HelpManager;

typedef struct {
    char pad00[0x14];
    unsigned int field14;
    char pad18[0xC];
    int mode;
} HelpDisplay;

typedef struct {
    char pad00[0x30];
    float position[3];
    char pad3C[0xC4];
    short level;
    char pad102[0x4A2];
    Item *watched;
} LocalPlayer;

extern HelpDisplay *D_001F3FAC;
extern unsigned char D_00200B14;
extern LocalPlayer D_00235140;
extern char D_00223158[], D_00223168[], D_00223180[], D_00223190[];
extern char D_002231A8[], D_002231B8[], D_002231D0[], D_002231E8[], D_00223200[];

extern void func_0B3C68(void *message);
extern void func_0B3C38(void *message, void *index, void *mask);
extern int func_0B3560(void *message);
extern int func_0B3CA0(int index);
extern int func_084708(void *shape, float *point);
extern Item *func_03BD38(void);

static __inline__ void show(char *message, int index)
{
    func_0B3C68((void *)index);
    func_0B3C38(message, (void *)index, (void *)-1);
}

static __inline__ unsigned int set_bit(unsigned int flags, unsigned int bit,
                                        unsigned int value)
{
    return (flags & ~(1U << bit)) | ((value & 1U) << bit);
}

void func_18AFA0(HelpManager *manager)
{
    State *state = manager->state;
    Config *config = manager->config;
    LocalPlayer *player = &D_00235140;
    unsigned int saved;
    unsigned int count;
    int hit;

    state->elapsed += 0.03333333507180214f;
    if (D_00200B14 == 0 && state->elapsed > 600.0f) {
        saved = D_001F3FAC->field14;
        D_001F3FAC->field14 = 0;
        show(D_00223158, -0x39);
        state->elapsed = 0.0f;
        D_001F3FAC->field14 = saved;
    }
    if ((state->flags & 0x100) == 0) {
        if (player->level == 0x24) {
            state->flags |= 0x100;
        } else if (++state->timeout >= 0x3840) {
            func_0B3C38(D_00223168, (void *)-0x2D, (void *)-1);
            state->flags |= 0x100;
        }
    }
    if ((state->flags & 1) == 0 && player->watched != 0 &&
        player->watched->model->id != 0x9707D8E6U) {
        if (state->watched == 0)
            state->watched = player->watched;
        else
            state->flags = set_bit(state->flags, 0, state->watched != player->watched);
    }

    hit = func_084708(config->trigger0, player->position);
    if (hit != 0 && (state->flags & 2) == 0 && D_001F3FAC->mode != 2) {
        count = ++state->count0;
        if (count == 1 || count >= 3)
            show(D_00223180, -4);
        state->flags = set_bit(state->flags, 1, hit);
    }
    if (func_03BD38() == config->target) {
        state->flags |= 4;
    } else if ((state->flags & 4) != 0 && config->target->kind != 2) {
        state->flags &= ~4U;
        if (++state->count1 >= 3)
            show(D_00223190, -5);
    }
    hit = func_084708(config->trigger2, player->position);
    if (hit != 0 && (state->flags & 8) == 0 && D_001F3FAC->mode != 2) {
        state->flags |= 8;
        count = ++state->count2;
        if (count == 1 || count >= 3)
            show(D_002231A8, -6);
        state->flags = set_bit(state->flags, 3, hit);
    }

    if (config->tracked != 0) {
        if (config->tracked->flags & 6) {
            config->tracked = 0;
        } else {
            hit = func_084708(config->trigger3, player->position);
            if (hit != 0 && D_001F3FAC->mode != 2) {
                count = ++state->count3;
                if ((state->flags & 0x10) == 0 || count >= 600) {
                    state->count3 = 0;
                    show(D_002231B8, -7);
                }
                state->flags = set_bit(state->flags, 4, hit);
            }
        }
    }

    if ((state->flags & 1) == 0 && func_084708(config->trigger4, player->position)) {
        func_0B3C38(D_002231D0, (void *)-8, (void *)-1);
        state->flags |= 1;
    }
    if ((state->flags & 0x80) == 0) {
        state->flags = set_bit(state->flags, 7, player->level == 0x1F);
        if ((state->flags & 0x80) == 0) {
            hit = func_084708(config->trigger5, player->position);
            if (hit != 0 && (state->flags & 0x20) == 0) {
                count = ++state->count5;
                if (count == 1 || count >= 4)
                    show(D_002231E8, -9);
                state->flags = set_bit(state->flags, 5, hit);
            }
        }
    }
    hit = func_084708(config->trigger6, player->position);
    if (hit != 0 && (state->flags & 0x40) == 0) {
        if (++state->count6 >= 3)
            show(D_00223200, -10);
        state->flags = set_bit(state->flags, 6, hit);
    }

    if (func_0B3560((void *)-11) == 0) {
        if (D_001F3FAC->mode == 2)
            func_0B3CA0(-11);
        else if (func_084708(config->trigger8, player->position))
            func_0B3C38(0, (void *)-11, (void *)-1);
    }
    if (func_0B3560((void *)-0x9F) == 0) {
        if (D_001F3FAC->mode == 2)
            func_0B3CA0(-0x9F);
        else if (func_084708(config->trigger9, player->position))
            func_0B3C38(0, (void *)-0x9F, (void *)-1);
    }
}
