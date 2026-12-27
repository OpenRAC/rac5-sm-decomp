/* RAC5 role
 * Symbol: func_171E48
 * Name: UpdateFire
 * Kind: descriptive
 * Subsystem: Objects / Fire
 * Confidence: high
 * Behavior: Per-frame step of a fire. While the player position lies in the
 *   outer trigger volume it starts the fire effects once and, for variant 0,
 *   emits smoke particles at a steady rate of two thirds of a particle per
 *   frame, half a unit above the object. When the player is outside, running
 *   effects are stopped and the step ends. When the player is also inside the
 *   inner volume, a hit is sent with the damage of the object, or with a value
 *   from the tuning table on level 4.
 * Evidence: This is the update callback of the class Fire. func_172200 and
 *   func_1720F8 create and release its effects, func_084708 tests a point
 *   against a trigger volume, and D_002078A0 keeps the fraction of the
 *   particle count between frames. func_03BC00 passes the hit to the player
 *   record D_00235140.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x173198
 */

/* LEVEL_01.REL:0x173198 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

struct TriggerVolume;

typedef struct {
    struct TriggerVolume *outer;
    struct TriggerVolume *inner;
    float damage;
} Link;

typedef struct {
    Vec3 position;
    float parameters[9];
} Effect;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char variant;
    unsigned char ready;
    char pad47[0x0D];
    Link *link;
} Obj;

typedef struct {
    float first[2][4];
    float second[2][4];
} LevelTuning;

typedef struct {
    char pad00[0x30];
    float position[3];
} Player;

extern Player D_00235140;
extern Effect D_00220FC0;
extern float D_002078A0;
extern int D_00395E60[];
extern int D_0021A7F0;
extern LevelTuning D_00219E00[];

extern float floorf(float value);
extern int func_084708(const struct TriggerVolume *volume, const float *point);
extern void func_172200(Obj *object);
extern void func_1720F8(Obj *object);
extern void func_0EBAE8(int handle, Effect *effect, int count, float first, float step);
extern int func_028290(void);
extern int func_03BC00(int type, int count, Vec3 *position, int mode, Obj *owner, float damage);

static __inline__ void Emit(int handle, Effect *effect, float rate, float *timer)
{
    float step;
    float fraction;
    float total;
    float whole;

    step = 1.0f / rate;
    fraction = *timer;
    total = fraction + rate;
    whole = floorf(total);
    if (whole > 0.0f) {
        func_0EBAE8(handle, effect, (int)whole, (1.0f - fraction) * step, step);
        *timer = total - whole;
    } else {
        *timer = total;
    }
}

static __inline__ float LevelValue(int level, int slot)
{
    return D_00219E00[level - 1].second[func_028290()][slot];
}

static __inline__ void Smoke(Obj *object)
{
    Effect effect = D_00220FC0;

    effect.position.x = object->pos.x;
    effect.position.y = object->pos.y + 0.5f;
    effect.position.z = object->pos.z;
    Emit(D_00395E60[0], &effect, (0.6666666865348816f * STEP), &D_002078A0);
}

void func_171E48(Obj *object)
{
    Link *link = object->link;
    Player *player = &D_00235140;
    const float *point = player->position;

    if (func_084708(link->outer, point)) {
        if (!object->ready)
            func_172200(object);
        if (object->variant == 0)
            Smoke(object);
    } else if (object->ready == 1) {
        func_1720F8(object);
        return;
    }
    if (link->inner && func_084708(link->inner, point)) {
        if (D_0021A7F0 == 4) {
            float damage = LevelValue(4, 1);

            func_03BC00(0, 1, &object->pos, 0, object, damage);
        } else {
            func_03BC00(0, 1, &object->pos, 0, object, link->damage);
        }
    }
}
