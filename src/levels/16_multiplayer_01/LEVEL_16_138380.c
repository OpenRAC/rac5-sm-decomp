/* RAC5 role
 * Symbol: func_138380
 * Name: HandleActorHitEvent
 * Kind: descriptive
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Handles a hit or status event for an object. Objects already
 *   dying ignore everything but event 7 and get 1. Events 6 and 7 switch an
 *   animation effect on and off and the hurt timer is reduced by the given
 *   step. While time is left, a hit starts the hurt reaction (state 24) and
 *   the function returns 2. When the timer has run out it either plays the
 *   death reaction (state 25) or, for events 10 and 11, releases the sweep
 *   record and the animation at once, credits the source and returns 3.
 * Evidence: The reaction vectors come from func_013F70 and func_1868C8,
 *   func_1394D0 changes the state byte, func_086440 frees the record of the
 *   table D_001DE3F8 and func_113708 adds one point to the source. The names
 *   of the event numbers and the two strengths in D_001D20A8 and D_001D20B8
 *   are not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x138380; one complete USA placement
 */

/* LEVEL_16.REL:0x138380 */
typedef struct Obj Obj;
typedef struct AnimSet AnimSet;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    char padding00[0x30];
    AnimSet *animation;
} Config;

typedef struct {
    char padding00[0x10];
    unsigned short handle;
    char padding12;
    unsigned char pool;
    char padding14[0x20];
    Vec4 reaction;
    char padding44[0x20];
    float timer;
    char padding68[8];
    unsigned char slot;
} State;

struct Obj {
    char padding00[0x45];
    unsigned char mode;
    char padding46[0xe];
    Config *config;
    State *data;
};

extern Pool D_001DE3F8[];
extern float D_001D20A8[], D_001D20B8[];
extern void func_0155D8(Obj *obj, int enabled, AnimSet *animation,
                        unsigned int slot);
extern void func_013F70(Vec4 *out, Obj *obj, Vec3 *position, Vec4 *direction,
                        Obj *source);
extern void func_1868C8(Vec4 *out, Obj *obj, Vec3 *position, Vec4 *direction,
                        Obj *source, float horizontal, float vertical);
extern void func_1394D0(Obj *obj, int oldMode, int mode);
extern void func_086440(Pool *pool, unsigned int handle);
extern void func_14B0E0(AnimSet *animation, unsigned int slot);
extern void func_113708(Obj *obj, int points);

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_086440(pool, *handle);
        *handle = 0xFFFF;
    }
}

int func_138380(Obj *obj, int event, int variant, Vec3 *position, Vec4 *direction, Obj *source, float step)
{
    Config *config = obj->config;
    State *state = obj->data;

    if ((unsigned int)(obj->mode - 0x19) < 2U && event != 7) {
        return 1;
    }
    if (event != 10) {
        if (event == 6 && 0.0f < state->timer) {
            func_0155D8(obj, 1, config->animation, state->slot);
        } else if (event == 7) {
            func_0155D8(obj, 0, config->animation, state->slot);
        }
        state->timer -= step;
        if (!(state->timer <= 0.0f)) {
            goto alive;
        }
        if (event != 11) {
            goto die;
        }
    }
    Release(&D_001DE3F8[state->pool], &state->handle);
    func_14B0E0(config->animation, state->slot);
    goto score;
die:
    func_0155D8(obj, 0, config->animation, state->slot);
    func_1868C8(&state->reaction, obj, position, direction, source, D_001D20A8[variant], D_001D20B8[variant]);
    func_1394D0(obj, obj->mode, 0x19);
score:
    func_113708(source, 1);
    return 3;
alive:
    if (variant) {
        Vec4 *reaction = &state->reaction;

        func_013F70(reaction, obj, position, direction, source);
        reaction->w = 0.0f;
        func_1394D0(obj, obj->mode, 0x18);
    }
    return 2;
}
