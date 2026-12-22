/* RAC5 role
 * Symbol: func_156028
 * Name: SetGroupEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy in a group: leaves its slot,
 *   starts the animation of the new state and picks a speed or a variant at
 *   random.
 * Evidence: Its case table has 7 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x156028; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x156028 */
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
    char pad00[0x2C];
    struct Owner *owner;
    char pad30[0xE];
    unsigned char index;
    unsigned char variant;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    unsigned char phase;
    char pad47[1];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    char pad58[0x18];
    float timer;
};

extern int rand(void);
extern void func_16A2B8(struct Owner *owner, int index);
extern void func_16A140(struct Owner *owner, int index);
extern void func_07D358(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_156250(struct Moby *moby);

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline int RandomInt(int range, int low)
{
    int r = rand();

    return r % range + low;
}

void func_156028(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;

    if (moby->state == state) {
        return;
    }
    if (GetEntry(vars->owner, vars->index)->flags & 1) {
        func_16A2B8(vars->owner, vars->index);
    }
    switch (state) {
    case 3:
        func_07D358(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        func_07D358(moby, 5, 0.125f, 0, 1, 0.0f);
        func_156250(moby);
        moby->phase = 0;
        break;
    case 5:
        func_07D358(moby, 1, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = RandomRange(0.75f, 1.0f);
        break;
    case 6:
        func_07D358(moby, 4, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        func_16A140(vars->owner, vars->index);
        break;
    case 7:
        func_07D358(moby, 3, 0.125f, 0, 1, 0.0f);
        moby->timer = 0.0f;
        moby->phase = 0;
        vars->variant = RandomInt(2, 0);
        func_156250(moby);
        break;
    case 8:
        func_07D358(moby, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        func_07D358(moby, 6, 0.125f, 0, 1, 0.0f);
        break;
    }
    moby->state = state;
}
