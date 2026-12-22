/* RAC5 role
 * Symbol: func_136A48
 * Name: BoltCrankCamUpdate
 * Kind: descriptive
 * Subsystem: Bolt crank / Camera
 * Confidence: high
 * Behavior: In mode 1 it looks at both players and, when one of them uses
 *   the target stored in the camera state, points the camera along the target
 *   direction, starts a blend to a point 0.8 above the target, remembers the
 *   player and enters mode 2. In mode 2 it blends five camera values towards
 *   the stored ones over the remaining time and enters mode 3 with a short
 *   delay when func_037C50 reports that the player has stopped. In mode 3 it
 *   keeps the camera until the delay is over, forgets the player and returns
 *   to mode 1.
 * Evidence: This is the update slot of the BoltCrankCam class. func_037C60
 *   returns the object used by a player, func_002F78 and func_002D68 set the
 *   camera direction and position, and func_0032E0, func_003310, func_003340,
 *   func_003430 and func_003480 each blend one camera value. Which value each
 *   of the five stands for is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x136A48; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x136A48 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x20];
    Vec3 direction;
    char pad2C[4];
    Vec3 position;
} Target;

typedef struct Player Player;

typedef struct {
    Target *target;
    float a, b, c, d, e;
    float remaining;
    int pad1C;
    Player *player;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    State *state;
    char pad58[0x18];
    float delay;
} Object;

extern Player D_001E4090;
extern Player D_001E7A80;
extern int func_037C60(char *player);
extern void func_037D78(Player *player);
extern int func_037C50(char *player);
extern void func_037D00(Player *player, int clear);
extern void func_002FC8(float x, float y);
extern void func_0032E0(int first, float x, float y, int second);
extern void func_003310(int first, float x, float y, int second);
extern void func_003340(int first, float x, float y, int second);
extern void func_003430(float x, int first, float y, int second);
extern void func_003480(void *first, void *second, float x, float y);
extern void func_002FE0(int first, int second, int third);
extern void func_003788(int value);
extern void func_002F78(Vec3 *direction);
extern void func_002D68(float rate, Vec3 *position, int snap);

static __inline__ Player *GetPlayer(unsigned int index)
{
    switch (index) {
    case 1:
        return &D_001E7A80;
    case 0:
    default:
        return &D_001E4090;
    }
}

static __inline__ void Copy3(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void func_136A48(Object *o)
{
    State *state = o->state;
    Player *player;
    Player *user;
    Target *target;
    Vec3 position;
    float rate;
    unsigned int i;

    switch (o->mode) {
    case 1:
        for (i = 0; i < 2; i++) {
            player = GetPlayer(i);
            target = (Target *)func_037C60((char *)player);
            func_037D78(player);
            if (target != 0 && state->target == target) {
                o->mode = 2;
                func_002F78(&state->target->direction);
                Copy3(&position, &state->target->position);
                position.y += 0.8f;
                func_002D68(1.0f / 30.0f, &position, 0);
                func_037D00(player, 1);
                state->player = player;
                state->remaining = 1.0f;
                break;
            }
        }
        break;
    case 2:
        user = state->player;
        func_037D78(user);
        func_002FC8(0.0f, 0.0f);
        rate = 1.0f;
        if (!(state->remaining < 1.0f / 30.0f))
            rate = (1.0f / 30.0f) / state->remaining;
        func_0032E0(100, state->a, rate, 1);
        func_003310(100, state->b - 0.8f, rate, 1);
        func_003340(100, state->e, rate, 1);
        func_003430(state->d, 100, rate, 1);
        func_003480((void *)100, (void *)1, state->c - 0.8f, rate);
        func_002FE0(0, 1, 1);
        func_003788(0);
        func_037D00(user, 1);
        state->remaining -= 1.0f / 30.0f;
        if (state->remaining < 0.0f)
            state->remaining = 0.0f;
        if (!func_037C50((char *)user)) {
            o->mode = 3;
            o->delay = 10.000199317932129f;
        }
        break;
    case 3:
        func_037D78(state->player);
        func_002FE0(0, 1, 1);
        func_003788(0);
        o->delay -= 1.0f;
        if (o->delay <= 0.0f) {
            state->player = 0;
            o->mode = 1;
        }
        break;
    }
}
