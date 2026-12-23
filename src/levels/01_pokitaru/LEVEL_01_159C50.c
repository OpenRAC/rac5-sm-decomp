/* RAC5 role
 * Symbol: func_159C50
 * Name: UpdateCrab
 * Kind: descriptive
 * Subsystem: Enemies / Crab
 * Confidence: high
 * Behavior: Per-frame update of a crab enemy: counts its timer down, starts
 *   the held state when its group slot asks for it, removes the model scale
 *   from the three axes, runs the handler of the current state and applies the
 *   scale again. Afterwards it stops the looping sound unless animation 15, 16
 *   or 18 plays, and removes the crab when animation 8 plays below height
 *   -100. Returns nothing.
 * Evidence: The original class callback table names this slot Crab::update;
 *   func_15C260 changes the state, func_07CE40 returns the playing animation,
 *   SND_StopPositionalSound ends the sound and func_07C670 removes the object.
 *   The meaning of every state number is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x159C50; one complete USA placement
 */

/* LEVEL_01.REL:0x159C50 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x19];
    unsigned char state;
    char pad_1A[2];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} Group;

typedef struct {
    char pad_00[8];
    float x_rate;
    float z_rate;
    char pad_10[0x38 - 0x10];
    Group *group;
    char pad_3C[8];
    float scale;
} Config;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
} Target;

typedef struct {
    char pad_00[0x44];
    float goal[4];
    char pad_54[0x64 - 0x54];
    int time;
    char pad_68[4];
    Target *target;
    void *sound;
    char pad_74[4];
    float inverse_scale;
    char pad_7C[3];
    unsigned char next_state;
    unsigned char slot;
} State;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 pos;
    char pad_3C[0x45 - 0x3C];
    unsigned char state;
    char pad_46[0x54 - 0x46];
    Config *config;
    State *work;
} Crab;

extern float D_0021E9A4[];
extern float D_0021EA40[];

extern void SND_StopPositionalSound__FP14SND_Positionalb(void *sound, int now);
extern float func_013768(Crab *crab, float *x_rate, float *z_rate, float *target, float *spring);
extern void func_013878(Crab *crab, float *x_rate, float *z_rate, float *target, float *spring);
extern void func_07C670(Crab *crab, int notify);
extern int func_07CAB8(Crab *crab, int mode);
extern void func_07CD28(Crab *crab, int animation, int c, int d, float blend, float start);
extern int func_07CE40(Crab *crab);
extern void func_15A560(Crab *crab);
extern void func_15A680(Crab *crab);
extern void func_15A6C0(Crab *crab);
extern void func_15A750(Crab *crab);
extern void func_15A7B8(Crab *crab);
extern void func_15A800(Crab *crab);
extern void func_15AA38(Crab *crab);
extern void func_15AC18(Crab *crab);
extern void func_15ACC0(Crab *crab);
extern void func_15AED0(Crab *crab);
extern void func_15B148(Crab *crab);
extern void func_15B270(Crab *crab);
extern void func_15B2F8(Crab *crab);
extern void func_15B440(Crab *crab);
extern void func_15B738(Crab *crab);
extern void func_15BA58(Crab *crab);
extern void func_15BDE0(Crab *crab);
extern void func_15BF38(Crab *crab);
extern void func_15BFE0(Crab *crab);
extern void func_15C100(Crab *crab);
extern void func_15C260(Crab *crab, unsigned char old_state, unsigned char new_state);
extern int func_15C960(Crab *crab);

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ Slot *GetSlot(Group *group, int index)
{
    return &group->slots[index];
}

static __inline__ void SetState(Crab *crab, unsigned char state)
{
    func_15C260(crab, crab->state, state);
}

static __inline__ void RemoveScale(Crab *crab)
{
    State *work = crab->work;

    if (work->inverse_scale != 1.0f) {
        Scale(&crab->right, work->inverse_scale);
        Scale(&crab->up, work->inverse_scale);
        Scale(&crab->forward, work->inverse_scale);
    }
}

static __inline__ void ApplyScale(Crab *crab)
{
    Config *config = crab->config;

    if (config->scale != 1.0f) {
        Scale(&crab->right, config->scale);
        Scale(&crab->up, config->scale);
        Scale(&crab->forward, config->scale);
    }
}

void func_159C50(Crab *crab)
{
    State *work = crab->work;
    Config *config = crab->config;
    int animation;

    work->time--;
    if (config->group != 0) {
        if (crab->state == 4 || crab->state == 17 || crab->state == 16 || crab->state == 18) {
            if (GetSlot(config->group, work->slot)->state == 1) {
                SetState(crab, 23);
            }
        }
    }
    RemoveScale(crab);
    switch (crab->state) {
    case 1:
        func_15A560(crab);
        break;
    case 7:
        func_15A680(crab);
        break;
    case 8:
        func_15A6C0(crab);
        break;
    case 4:
        func_15AED0(crab);
        break;
    case 5:
        func_15A750(crab);
        break;
    case 6:
        func_15A7B8(crab);
        break;
    case 9:
        if (func_013768(crab, &config->x_rate, &config->z_rate, &work->target->pos.x, D_0021E9A4) >= 0.9f) {
            SetState(crab, 10);
        }
        break;
    case 10:
        if (func_07CAB8(crab, 0)) {
            func_07CD28(crab, 6, 0, 1, 0.15f, 0.0f);
        }
        break;
    case 11:
        func_15A800(crab);
        break;
    case 12:
        func_15AA38(crab);
        break;
    case 13:
        func_15B148(crab);
        break;
    case 22:
        func_15AC18(crab);
        break;
    case 15:
        func_15ACC0(crab);
        break;
    case 25:
        func_15B270(crab);
        break;
    case 16:
        func_15B440(crab);
        break;
    case 17:
        func_15B738(crab);
        break;
    case 18:
        func_15BA58(crab);
        break;
    case 19:
        func_15BDE0(crab);
        break;
    case 20:
        func_15BF38(crab);
        break;
    case 21:
        func_15BFE0(crab);
        break;
    case 23:
        func_15C100(crab);
        break;
    case 24:
        func_013878(crab, &config->x_rate, &config->z_rate, work->goal, D_0021EA40);
        if (func_07CAB8(crab, 0)) {
            if (work->next_state == 8) {
                SetState(crab, 8);
            } else {
                SetState(crab, func_15C960(crab));
            }
        }
        break;
    case 14:
        SetState(crab, func_15C960(crab));
        break;
    case 26:
        func_15B2F8(crab);
        break;
    }
    ApplyScale(crab);
    animation = func_07CE40(crab);
    if (animation != 15 && animation != 16 && animation != 18) {
        if (work->sound != 0) {
            SND_StopPositionalSound__FP14SND_Positionalb(work->sound, 1);
            work->sound = 0;
        }
    }
    if (animation == 8) {
        if (crab->pos.y < -100.0f) {
            func_07C670(crab, 1);
        }
    }
}
