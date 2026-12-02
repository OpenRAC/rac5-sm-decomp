/* USA LEVEL_16.REL:0x136A48, 792 bytes.
 * Drive the player camera while the requested target is active.
 * gnu-ee-trial-divpad links 780 bytes with 172 differing words from +0xC.
 * Recover the selection loop and the original layout of the camera parameter lifetimes.
 */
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
extern void func_0032E0(int first, int second, float x, float y);
extern void func_003310(int first, int second, float x, float y);
extern void func_003340(int first, float x, float y, int second);
extern void func_003430(int first, int second, float x, float y);
extern void func_003480(int first, int second, float x, float y);
extern void func_002FE0(int first, int second, int third);
extern void func_003788(int value);
extern void func_002F78(Vec3 *direction);
extern void func_002D68(float rate, Vec3 *position, int snap);

void func_136A48(Object *o)
{
    State *state = o->state;
    Player *player;
    Target *target;
    Vec3 position;
    float step = 1.0f / 30.0f;
    float rate;
    int i;

    switch (o->mode) {
    case 1:
        for (i = 0; i < 2; i++) {
            switch (i) {
            case 1:
                player = &D_001E7A80;
                break;
            default:
                player = &D_001E4090;
                break;
            }
            target = (Target *)func_037C60((char *)player);
            func_037D78(player);
            if (target != 0 && target == state->target) {
                o->mode = 2;
                func_002F78(&state->target->direction);
                position = state->target->position;
                position.y += 0.8f;
                func_002D68(step, &position, 0);
                func_037D00(player, 1);
                state->player = player;
                state->remaining = 1.0f;
                break;
            }
        }
        break;
    case 2:
        player = state->player;
        func_037D78(player);
        func_002FC8(0.0f, 0.0f);
        rate = 1.0f;
        if (!(state->remaining < step))
            rate = step / state->remaining;
        func_0032E0(100, 1, state->a, rate);
        func_003310(100, 1, state->b - 0.8f, rate);
        func_003340(100, state->e, rate, 1);
        func_003430(100, 1, state->d, rate);
        func_003480(100, 1, state->c - 0.8f, rate);
        func_002FE0(0, 1, 1);
        func_003788(0);
        func_037D00(player, 1);
        state->remaining -= step;
        if (state->remaining < 0.0f)
            state->remaining = 0.0f;
        if (!func_037C50((char *)player)) {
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
