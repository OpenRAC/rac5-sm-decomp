/* RAC5 role
 * Symbol: func_153FB8
 * Name: MonsterRamMP_update
 * Kind: descriptive
 * Subsystem: Moby classes / MonsterRamMP
 * Confidence: high
 * Behavior: Runs one frame of the multiplayer ram monster. The mode timer
 *   and a tick counter go down, then the current mode decides: modes 3 and 4
 *   idle and look for a player inside the wake area, modes 5, 6, 9, 10 and 12
 *   to 14 call their own routines, modes 7, 8 and 11 wait for an animation and
 *   pick the next step toward the target, mode 15 hits the target once within
 *   the hit window of the attack animation, mode 19 turns the monster in
 *   steps, mode 20 plays the two-step death effect, and mode 21 fades the
 *   alpha out, removes the monster from the collision pool and frees its group
 *   slot.
 * Evidence: The function is the update slot of the class MonsterRamMP.
 *   func_154A90 is the mode change, func_1548F0 picks the next mode from the
 *   distance and angle to the target, func_113128 finds the nearest player in
 *   an area, func_06FBB8 reports the end of an animation, func_0868F0 removes
 *   a pool entry and func_145448 clears a group slot. The names of the single
 *   modes are inferred from these calls.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x153FB8; one complete USA placement
 */

/* LEVEL_19.REL:0x153FB8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

struct TriggerVolume;
typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    int (*hit)(Object *target, int element, int hit_class, const Vec4 *position, const Vec4 *direction, Object *source, float amount);
} Class;

typedef struct {
    char pad00[8];
    float turn_x;
    float turn_z;
    char pad10[0x1C];
    const struct TriggerVolume *wake_area;
    void *group;
    char pad34[4];
    const struct TriggerVolume *chase_area;
} Settings;

typedef struct {
    unsigned short sweep;
    char pad02;
    unsigned char pool;
    char pad04[0x20];
    Vec4 direction;
    char pad34[0xC];
    Object *target;
    char pad44[8];
    int ticks;
    unsigned char slot;
    unsigned char has_hit;
} State;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Class *type;
    char pad44;
    unsigned char mode;
    unsigned char step;
    char pad47[0xD];
    Settings *settings;
    State *state;
    char pad5C[0xC];
    unsigned int color;
    char pad6C[4];
    float time;
};

typedef struct {
    char pad000[0x59C];
    Object *object;
} Hero;

typedef struct {
    unsigned char prepare, first, last, blend;
} Steps;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    int head[4];
    float values[8][8];
} TuningTable;

extern int D_001C52C8;
extern TuningTable D_001CFED0;
extern int D_001D16A0;
extern float D_001D5980[];
extern Steps D_001D59F0;
extern Pool D_001DE578[];

extern int rand(void);
extern void func_0130F0(Object *object, float *turn_x, float *turn_z, const Vec4 *target, const float *spring);
extern int func_013BD0(Object *object, Object *target, float height, float range, float cone);
extern float func_06FB90(Object *object);
extern int func_06FBB8(Object *object, int flag);
extern int func_076698(const struct TriggerVolume *volume, const float *point);
extern void func_0868F0(Pool *pool, unsigned int index);
extern Hero *func_113128(const float *position, const struct TriggerVolume *area, float *distance);
extern void func_145448(void *group, int slot);
extern int func_1548F0(Object *object);
extern void func_154A90(Object *object, int from, int to);
extern void func_154EA8(Object *object);
extern void func_155138(Object *object);
extern void func_155398(Object *object);
extern void func_1556C0(Object *object);
extern void func_155B88(Object *object);
extern int func_183858(void *effect, Object *object, unsigned char *step, Steps steps, float time);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float GetTuning(int column)
{
    return D_001CFED0.values[D_001D16A0 - 16][column];
}

static __inline__ void SetMode(Object *object, int mode)
{
    func_154A90(object, object->mode, mode);
}

static __inline__ unsigned char FindTarget(Object *object)
{
    State *state = object->state;
    Hero *hero = func_113128(&object->position.x, object->settings->wake_area, 0);

    if (hero != 0 && hero->object != 0) {
        state->target = hero->object;
        return 1;
    }
    return 0;
}

static __inline__ unsigned char LostTarget(Object *object)
{
    State *state = object->state;

    if (object->settings->chase_area != 0) {
        if (func_076698(object->settings->chase_area, &state->target->position.x) == 0) {
            state->target = 0;
            return 1;
        }
    }
    return 0;
}

static __inline__ void RemoveFromPool(Pool *pool, unsigned short *index)
{
    if (*index != 0xFFFF) {
        func_0868F0(pool, *index);
        *index = 0xFFFF;
    }
}

void func_153FB8(Object *object)
{
    State *state = object->state;
    Settings *settings = object->settings;

    object->time -= 1.0f;
    state->ticks--;
    switch (object->mode) {
    case 3:
        if (FindTarget(object)) {
            SetMode(object, 7);
        }
        if (object->time <= 0.0f) {
            if (Random() <= 0.5f) {
                SetMode(object, 5);
            } else {
                SetMode(object, 4);
            }
        }
        break;
    case 4:
        if (FindTarget(object)) {
            SetMode(object, 7);
        } else if (func_06FBB8(object, 0)) {
            SetMode(object, 3);
        }
        break;
    case 5:
        func_155138(object);
        break;
    case 6:
        func_155398(object);
        break;
    case 7:
        if (func_06FBB8(object, 0)) {
            SetMode(object, func_1548F0(object));
        }
        break;
    case 8:
        if (LostTarget(object)) {
            SetMode(object, 3);
        } else if (func_06FBB8(object, 0)) {
            SetMode(object, 9);
        }
        break;
    case 9:
        func_1556C0(object);
        break;
    case 10:
        func_155B88(object);
        break;
    case 11:
        if (func_06FBB8(object, 0)) {
            SetMode(object, func_1548F0(object));
        }
        break;
    case 12:
    case 13:
    case 14:
        func_154EA8(object);
        break;
    case 15: {
        float time = func_06FB90(object);

        if (!state->has_hit && time >= 0.46666667f && time < 0.53333336f) {
            if (func_013BD0(object, state->target, 0.9f, 9.0f, 0.86602539f)) {
                state->target->type->hit(state->target, 2, 1, &object->position, 0, object, GetTuning(1));
                state->has_hit = 1;
            }
        }
        if (func_06FBB8(object, 0)) {
            state->has_hit = 0;
            func_154A90(object, 0xFF, func_1548F0(object));
        }
        break;
    }
    case 19:
        func_0130F0(object, &settings->turn_x, &settings->turn_z, &state->direction, D_001D5980);
        if (func_06FBB8(object, 0)) {
            SetMode(object, func_1548F0(object));
        }
        break;
    case 20: {
        Steps steps = D_001D59F0;

        if (func_183858(&state->direction, object, &object->step, steps, 0.75f)) {
            SetMode(object, 21);
        }
        break;
    }
    case 21: {
        int alpha = ((unsigned char *)&object->color)[3];

        alpha -= D_001C52C8;
        if (alpha <= 0) {
            RemoveFromPool(&D_001DE578[state->pool], &state->sweep);
            func_145448(settings->group, state->slot);
        } else {
            object->color = (alpha << 24) | 0xFFFFFF;
        }
        break;
    }
    }
}
