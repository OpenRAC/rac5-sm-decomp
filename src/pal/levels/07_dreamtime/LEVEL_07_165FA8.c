/* RAC5 role
 * Symbol: func_165FA8
 * Name: UpdateJointEffects
 * Kind: descriptive
 * Subsystem: Enemies / Effects
 * Confidence: medium
 * Behavior: Refreshes the attachment point in the state record from the
 *   joint that its selector chooses, unless the selector is -1 or 1. When flag
 *   bit 0x20 of the actor is clear it then emits two particle effects at
 *   joints 13 and 11, moving opposite to the actor direction at one sixth of
 *   its size.
 * Evidence: func_07F200 returns the position of a numbered joint, and
 *   func_1F6DC0 creates several particles from a handle, a settings block, a
 *   position and a direction. The class of the actor is not known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1672D8
 */

/* LEVEL_07.REL:0x1672D8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xCC];
    Vec3 attachment;
    char pad_D8[0x3A];
    signed char selector;
} State;

typedef struct {
    char pad_00[0x20];
    Vec3 direction;
    char pad_2C[0x2C];
    State *state;
    char pad_5C[8];
    int flags;
} Actor;

typedef struct {
    float values[16];
} Effect;

extern int D_00234AC8[];
extern Effect D_0021B940;
extern int D_0021B980;
extern Effect D_0021B988;
extern int D_0021B9C8;

extern void func_07F200(Actor *actor, Vec3 *position, int joint);
extern void func_1F6DC0(int handle, Effect *effect, Vec3 *position, Vec3 *direction, int count, float spread, float scale);

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Scale(Vec3 *vector, float factor)
{
    vector->x *= factor;
    vector->y *= factor;
    vector->z *= factor;
}

void func_165FA8(Actor *actor)
{
    State *state = actor->state;
    Vec3 position;
    Vec3 direction;

    if (state->selector != -1 && state->selector != 1)
        func_07F200(actor, &state->attachment, D_00234AC8[state->selector]);
    if (actor->flags & 0x20)
        return;
    func_07F200(actor, &position, 13);
    Negate(&direction, &actor->direction);
    Scale(&direction, (0.16666667f * STEP));
    func_1F6DC0(D_0021B980, &D_0021B940, &position, &direction, 4, 0.0f, 0.0f);
    func_1F6DC0(D_0021B9C8, &D_0021B988, &position, &direction, 2, 0.0f, 0.0f);
    func_07F200(actor, &position, 11);
    func_1F6DC0(D_0021B980, &D_0021B940, &position, &direction, 4, 0.0f, 0.0f);
    func_1F6DC0(D_0021B9C8, &D_0021B988, &position, &direction, 2, 0.0f, 0.0f);
}
