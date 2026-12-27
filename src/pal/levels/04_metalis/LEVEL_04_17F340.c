/* RAC5 role
 * Symbol: func_17F340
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
 * Evidence: This is the update callback of the class Fire. func_17F6F8 and
 *   func_17F5F0 create and release its effects, func_087C38 tests a point
 *   against a trigger volume, and D_002210C0 keeps the fraction of the
 *   particle count between frames. func_03D690 passes the hit to the player
 *   record D_0024F950.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x180678
 */

/* LEVEL_04.REL:0x180678 */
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

extern Player D_0024F950;
extern Effect D_0023AC60;
extern float D_002210C0;
extern int D_003B06B0[];
extern int D_00234170;
extern LevelTuning D_00233780[];

extern float floorf(float value);
extern int func_087C38(const struct TriggerVolume *volume, const float *point);
extern void func_17F6F8(Obj *object);
extern void func_17F5F0(Obj *object);
extern void func_0F12E8(int handle, Effect *effect, int count, float first, float step);
extern int func_027EF8(void);
extern int func_03D690(int type, int count, Vec3 *position, int mode, Obj *owner, float damage);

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
        func_0F12E8(handle, effect, (int)whole, (1.0f - fraction) * step, step);
        *timer = total - whole;
    } else {
        *timer = total;
    }
}

static __inline__ float LevelValue(int level, int slot)
{
    return D_00233780[level - 1].second[func_027EF8()][slot];
}

static __inline__ void Smoke(Obj *object)
{
    Effect effect = D_0023AC60;

    effect.position.x = object->pos.x;
    effect.position.y = object->pos.y + 0.5f;
    effect.position.z = object->pos.z;
    Emit(D_003B06B0[0], &effect, (0.6666666865348816f * STEP), &D_002210C0);
}

void func_17F340(Obj *object)
{
    Link *link = object->link;
    Player *player = &D_0024F950;
    const float *point = player->position;

    if (func_087C38(link->outer, point)) {
        if (!object->ready)
            func_17F6F8(object);
        if (object->variant == 0)
            Smoke(object);
    } else if (object->ready == 1) {
        func_17F5F0(object);
        return;
    }
    if (link->inner && func_087C38(link->inner, point)) {
        if (D_00234170 == 4) {
            float damage = LevelValue(4, 1);

            func_03D690(0, 1, &object->pos, 0, object, damage);
        } else {
            func_03D690(0, 1, &object->pos, 0, object, link->damage);
        }
    }
}
