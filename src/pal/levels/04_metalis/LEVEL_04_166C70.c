/* RAC5 role
 * Symbol: func_166C70
 * Name: UpdateAttachedDamageEffects
 * Kind: descriptive
 * Subsystem: Effects / Damage
 * Confidence: medium
 * Behavior: Runs the four effect steps of an object for one frame: an effect
 *   record of the object, a second one with the transform and velocity, the
 *   damage effects scaled by the health ratio of the player, and a flame
 *   effect with a fixed strength of one sixth.
 * Evidence: func_1F0B48 is the damage effect update and receives the ratio
 *   of the two health fields of D_0024F950; func_1E4E30 is the flame effect
 *   and uses the preset D_00244810. The meaning of the value in D_00244798
 *   that goes to func_032890 is not established.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x167F90
 */

/* LEVEL_04.REL:0x167F90 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { float x, y, z; } Vec3;
typedef struct Object {
    char pad00[0x34];
    float scale;
    char pad38[0x20];
    struct State *state;
} Object;
typedef struct State {
    char pad00[0x90];
    void *transform;
    char light[0x18];
    char effect[0x80];
    char velocity[4];
} State;
typedef struct { char pad[0x96C]; float health; float maximum; } Hero;
extern Hero D_0024F950;
extern char D_00244830[];
extern char D_00244810[];
extern int D_00244798;
extern void func_1E7190(void *effect, int object, void *preset);
extern void func_032890(void *state, int object, void *transform, void *velocity, int value);
extern void func_1F0B48(void *light, void *transform, Object *source, float health, float scale);
extern void func_1E4E30(Object *object, void *settings, float high);

void func_166C70(Object *object)
{
    State *state = object->state;
    Hero *hero = &D_0024F950;

    func_1E7190(state->effect, (int)object, D_00244830);
    func_032890(state, (int)object, state->transform, state->velocity, D_00244798);
    func_1F0B48(state->light, state->transform, object, hero->health / hero->maximum, object->scale);
    func_1E4E30(object, D_00244810, (0.16666667f * STEP));
}
