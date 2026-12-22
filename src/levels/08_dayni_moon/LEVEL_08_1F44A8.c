/* RAC5 role
 * Symbol: func_1F44A8
 * Name: UpdateThresherA
 * Kind: descriptive
 * Subsystem: Moby / ThresherA
 * Confidence: high
 * Behavior: Updates the thresher: swings it between two positions with a
 *   damped spring, waits at each end and drives its two linked objects.
 * Evidence: It is the registered update callback of the class ThresherA
 *   (config/levels/class_callbacks.tsv). Its case table has 6 entries. The
 *   meaning of the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F44A8; one complete USA placement
 */

/* LEVEL_08.REL:0x1F44A8 */
struct Vars {
    float delay;
    struct Moby *linked;
    float amount;
};

struct Data {
    int handle;
    float speed;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[0x14];
    float timer;
};

extern struct Moby *D_00252744;
extern float D_00276CF0[];
extern float D_00276D00[];
extern void func_0845F8(struct Moby *moby, int notify);
extern void func_1F4218(float step, struct Moby *moby);
extern void func_1F47D8(struct Moby *moby, float *a, float *b);
extern void func_1F51B0(int handle, float amount);
extern void func_1F5048(struct Moby *moby, float amount);

static inline float Spring(float value, float target, float *speed)
{
    float distance = value - target;
    float push = (*speed + distance * 0.40000004f) * 0.67032003f;
    float next = push + distance * 0.67032003f;

    *speed = push - next * 0.40000004f;
    return next + target;
}

void func_1F44A8(struct Moby *moby)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    float before;

    if (D_00252744->state >= 2) {
        func_0845F8(moby, 1);
        return;
    }
    switch (moby->state) {
    case 0:
        func_1F4218(1.0f, moby);
        moby->state = 1;
        return;
    case 1:
        return;
    case 2:
        before = moby->timer;
        moby->timer = Spring(before, 0.0f, &data->speed);
        if (moby->timer <= 0.0033333336f) {
            func_1F4218(-before, moby);
            moby->state = 3;
            moby->timer = vars->delay;
            data->speed = 0.0f;
        } else {
            func_1F4218(moby->timer - before, moby);
        }
        func_1F47D8(moby, D_00276CF0, D_00276D00);
        break;
    case 3:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            moby->timer = 0.0f;
            moby->state = 4;
        }
        func_1F47D8(moby, D_00276CF0, D_00276D00);
        break;
    case 4:
        before = moby->timer;
        moby->timer = Spring(before, 1.0f, &data->speed);
        if (moby->timer >= 0.99666667f) {
            func_1F4218(1.0f - before, moby);
            moby->state = 5;
            moby->timer = vars->delay;
            data->speed = 0.0f;
        } else {
            func_1F4218(moby->timer - before, moby);
        }
        func_1F47D8(moby, D_00276CF0, D_00276D00);
        break;
    case 5:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            moby->timer = 1.0f;
            moby->state = 2;
        }
        func_1F47D8(moby, D_00276CF0, D_00276D00);
        break;
    }
    func_1F51B0(data->handle, vars->amount);
    func_1F5048(vars->linked, vars->amount);
}
