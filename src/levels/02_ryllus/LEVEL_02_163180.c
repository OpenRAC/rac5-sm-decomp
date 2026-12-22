/* RAC5 role
 * Symbol: func_163180
 * Name: UpdateBuryBlossom
 * Kind: descriptive
 * Subsystem: Enemies / BuryBlossom
 * Confidence: medium
 * Behavior: Runs one frame of a burying blossom. It stores whether its
 *   trigger volume is off in flag 0x20 and stops there when it is. Otherwise
 *   it counts two delays down and runs one of twelve states: waiting until the
 *   target is within 30 units, playing animations, holding still for a time,
 *   following the target, and leaving through a fade over 30 frames before the
 *   object is removed. In state 9 the damage taken is compared with a tuning
 *   value to choose between dying and going on.
 * Evidence: The class table of BuryBlossom names this function as its update
 *   callback. func_163700 switches the state and func_163DC0 chooses the next
 *   one; func_0833A0 tells whether the animation has ended, func_127300 blends
 *   the fade color and func_082F58 removes the object. The counter D_00248430
 *   and the exact purpose of the two delays are not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x163180; one complete USA placement
 */

/* LEVEL_02.REL:0x163180 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Vars {
    void *range;
    char pad04[4];
    void *trigger;
};

struct Data {
    char pad00[0x64];
    float strength;
    int delay;
    struct Moby *target;
    int cooldown;
};

struct Moby {
    char pad00[0x30];
    struct Vec position;
    char pad3C[9];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

struct Progress {
    char pad00[8];
    unsigned char count;
    char pad09[3];
    unsigned char active;
};

/* values by level, slot and column */
struct Tuning {
    float values[10][4][4];
};

extern struct Progress D_00248430;
extern struct Tuning D_0022ED80;
extern int D_0022F770;
extern float sqrtf(float x);
extern int func_01ADF0(void *trigger);
extern float *func_01ACB0(void);
extern int func_0833A0(struct Moby *moby, int flag);
extern int func_163DC0(struct Moby *moby);
extern void func_163AA8(struct Moby *moby);
extern void func_163A08(struct Moby *moby);
extern void func_163AD8(struct Moby *moby, struct Vec *position);
extern int func_028A78(void);
extern void func_163700(struct Moby *moby, unsigned char from, unsigned char to);
extern void func_082F58(struct Moby *moby, int notify);
extern unsigned int func_127300(unsigned int from, unsigned int to, float amount);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float GetTuning(int column)
{
    return D_0022ED80.values[D_0022F770 - 1][func_028A78()][column];
}

static __inline__ void SubXZ(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = 0.0f;
    d[2] = a[2] - b[2];
}

static __inline__ float NormalizeXZ(float *v)
{
    float len;
    float root;
    float one = 1.0f;

    len = v[0] * v[0] + v[2] * v[2];
    if (len < 2.3841858e-7f)
        return 0.0f;
    root = Sqrt(len);
    len = one / root;
    v[0] = len * v[0];
    v[2] = len * v[2];
    return root;
}

static __inline__ float DistanceToTarget(float *pos)
{
    float dir[3];
    float *target = func_01ACB0();

    SubXZ(dir, target, pos);
    return NormalizeXZ(dir);
}

static __inline__ int IsTargetNear(struct Moby *moby, float range)
{
    if (func_01ADF0(moby->vars->range) == 0)
        return 0;
    return DistanceToTarget(&moby->position.x) <= range;
}

void func_163180(struct Moby *moby)
{
    struct Data *data = moby->data;
    int next;

    moby->flags = (moby->flags & ~0x20) | (((func_01ADF0(moby->vars->trigger) ^ 1) & 1) << 5);
    if ((moby->flags & 0x20) != 0) {
        return;
    }
    data->delay--;
    if (data->cooldown != 0) {
        data->cooldown--;
    }
    switch (moby->state) {
    case 1:
        if (IsTargetNear(moby, 30.0f)) {
            func_163700(moby, moby->state, 2);
        }
        break;
    case 2:
    case 10:
        if (func_0833A0(moby, 0) != 0) {
            next = func_163DC0(moby);
            func_163700(moby, moby->state, next);
        }
        break;
    case 3:
        next = func_163DC0(moby);
        func_163700(moby, moby->state, next);
        break;
    case 4:
        func_163AA8(moby);
        if (func_0833A0(moby, 0) != 0) {
            func_163700(moby, moby->state, 5);
        }
        break;
    case 5:
        func_163AA8(moby);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_163700(moby, moby->state, 6);
        }
        break;
    case 6:
        func_163A08(moby);
        break;
    case 7:
        func_163AA8(moby);
        if (func_0833A0(moby, 0) != 0) {
            func_163700(moby, moby->state, 8);
        }
        break;
    case 8:
        if (func_0833A0(moby, 0) != 0) {
            next = func_163DC0(moby);
            func_163700(moby, moby->state, next);
        }
        break;
    case 9:
        func_163AD8(moby, &data->target->position);
        if (func_0833A0(moby, 0) != 0) {
            if (D_00248430.active == 1) {
                D_00248430.count++;
            }
            if (GetTuning(2) <= data->strength) {
                func_163700(moby, moby->state, 11);
            } else {
                next = func_163DC0(moby);
                func_163700(moby, 255, next);
            }
        }
        break;
    case 11:
        if (func_0833A0(moby, 0) != 0) {
            func_163700(moby, moby->state, 12);
        }
        break;
    case 12:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_082F58(moby, 1);
        } else {
            moby->color = func_127300(0x2040, 0xFFFFFFFF, moby->timer / 30.0f);
        }
        break;
    }
}
