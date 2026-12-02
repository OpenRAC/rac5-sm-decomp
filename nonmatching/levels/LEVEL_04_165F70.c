/* USA LEVEL_04:0x165F70 and LEVEL_08:0x16CD00, 176 bytes each.
 * The +0xDC callback applies the private actor state to the linked actor.
 * Names in this attempt carry the Metalis addresses. Dayni Moon requires
 * reviewed local bindings. The pinned links are pending WSL transport.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char reserved_00[0x24];
    float amount;
    unsigned char mode;
} EffectState;

typedef struct {
    char reserved_00[0xc];
    Vec3 vector;
} EffectParams;

typedef struct {
    Vec3 row0;
    float pad0;
    Vec3 row1;
    float pad1;
    Vec3 row2;
    float pad2;
    char reserved_30[0x40];
    float angle;
} LinkedTransform;

typedef struct {
    char reserved_00[0x4];
    float rate;
    char reserved_08[0xcc];
    LinkedTransform *linked;
    float velocity;
    char blend[0xc];
    char reserved_e8[0x34];
    EffectState effect;
} State;

typedef struct {
    char reserved_00[0x34];
    float y;
    char reserved_38[0x20];
    State *state;
} Actor;

typedef struct {
    char reserved_00[0x96c];
    float amount;
    float duration;
} BlendTiming;

extern EffectParams D_002444F0;
extern int D_00244488;
extern BlendTiming D_0024F950;
extern char D_00237D50[];
extern void func_1E7190(EffectState *state, int owner, EffectParams *params);
extern void func_032890(State *state, int owner, LinkedTransform *linked,
                       float *velocity, int key);
extern void func_1F0B48(void *blend, LinkedTransform *linked, Actor *actor,
                       float ratio, float height);
extern void func_1E1530(State *state, Actor *actor, char *params, int index);
extern void func_1E2520(State *state, Actor *actor);

void func_165F70(Actor *actor)
{
    State *state = actor->state;

    func_1E7190(&state->effect, (int)actor, &D_002444F0);
    func_032890(state, (int)actor, state->linked, &state->velocity, D_00244488);
    func_1F0B48(state->blend, state->linked, actor,
                D_0024F950.amount / D_0024F950.duration, actor->y);
    func_1E1530(state, actor, D_00237D50, 0);
    func_1E2520(state, actor);
}
