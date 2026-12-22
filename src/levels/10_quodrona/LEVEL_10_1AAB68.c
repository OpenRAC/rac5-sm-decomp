/* RAC5 role
 * Symbol: func_1AAB68
 * Name: SetGroupEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy in a group: releases the linked
 *   object of the old state, starts the animation of the new one and updates
 *   its entry in the group.
 * Evidence: Its case table has 24 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1AAB68; one complete USA placement
 */

/* LEVEL_10.REL:0x1AAB68 */
struct Animation {
    char pad00[8];
    float speed;
};

struct Entry {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
};

struct Owner {
    char pad00[0x58];
    struct Entry *entries;
};

struct Vars {
    char pad00[0x30];
    struct Owner *owner;
};

struct Data {
    char pad00[0x69];
    unsigned char index;
    char pad6A[1];
    unsigned char animation;
    char *sound;
    int delay;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[2];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    struct Data *data;
};

extern int rand(void);
extern const float D_00234298;
extern char *D_001FCFAC;
extern void func_1CE138(char *sound);
extern void func_07D188(struct Moby *moby, float start, unsigned int animation);
extern void func_07D358(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_1E0240(struct Moby *moby, int effect, int c, float scale);
extern void func_1E26D0(struct Moby *moby, int state);
extern void func_16A2B8(struct Owner *owner, int index);
extern void func_16A140(struct Owner *owner, int index);

static inline int RandomInt(int range, int low)
{
    int r = rand();

    return r % range + low;
}

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

void func_1AAB68(struct Moby *moby, int state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    int busy = 0;

    switch (moby->state) {
    case 21:
        func_1CE138(data->sound);
        break;
    case 24:
        func_1CE138(data->sound);
        break;
    }
    switch (state) {
    case 3:
        state = 25;
        data->delay = RandomInt(39, 6);
        data->animation = 4;
        func_07D188(moby, D_00234298, 4);
        break;
    case 20:
        busy = 1;
    case 17:
    case 23:
        if (data->animation != 5) {
            data->animation = 5;
            func_07D358(moby, 5, D_00234298, 0, 1, 0.0f);
        }
        break;
    case 18:
        data->animation = 9;
        func_07D358(moby, 9, D_00234298, 0, 1, 0.0f);
        moby->animation->speed = 1.0f;
        break;
    case 21:
        data->animation = 8;
        func_07D358(moby, 8, D_00234298, 0, 1, 0.0f);
        busy = 1;
        break;
    case 22:
        data->animation = 4;
        func_07D358(moby, 4, D_00234298, 0, 1, 0.0f);
        busy = 1;
        break;
    case 25:
        data->delay = RandomInt(39, 6);
        data->animation = 4;
        func_07D358(moby, 4, D_00234298, 0, 1, 0.0f);
        break;
    case 24:
        data->animation = 8;
        func_07D358(moby, 8, D_00234298, 0, 1, 0.0f);
        break;
    case 26:
        data->animation = 3;
        func_07D358(moby, 3, D_00234298, 0, 1, 0.0f);
        break;
    case 9:
        func_1E0240(moby, *(int *)(D_001FCFAC + 0x13734), 21, 0.15f);
        break;
    }
    func_1E26D0(moby, state);
    if (GetEntry(vars->owner, data->index)->flags & 1) {
        if (!busy) {
            func_16A2B8(vars->owner, data->index);
        }
    } else if (busy) {
        func_16A140(vars->owner, data->index);
    }
}
