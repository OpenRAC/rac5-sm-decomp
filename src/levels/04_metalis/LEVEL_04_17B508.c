/* RAC5 role
 * Symbol: func_17B508
 * Name: UpdateEnemyRamTorso
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyRamTorso
 * Confidence: high
 * Behavior: Per-frame update of the torso of a ramming enemy. It copies its
 *   own visibility to the legs it rides on. In state 3 it only flashes until a
 *   timer ends. Otherwise it advances its clocks and runs its state: it steers
 *   toward the target (0), attacks for a limited time (1), stands still (2) or
 *   rams the target (4), and it returns to state 0 when the target is no
 *   longer a valid one. At the end it handles the triggers and arrival points
 *   of its navigation data and updates its animation.
 * Evidence: The function is the update slot of the EnemyRamTorso class.
 *   func_1D57E0 finds the next point on the way to the target position,
 *   func_17C230 and func_177720 turn it into movement with one of the tuning
 *   records at D_002447B8, func_1D5C38 checks the arrival points with
 *   func_17C210 as callback, and func_1E75B8 advances the animation. The class
 *   signature 0x4AA2D49A and the meaning of the target states are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17B508; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17B508 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x24];
    unsigned int signature;
} MobyClass;

typedef struct {
    float values[11];
} Tuning;

typedef struct {
    float speed;
    char pad04[0x84];
    unsigned char b88;
    unsigned char b89;
    unsigned char tuning;
    char pad8B;
    unsigned char ownsLegs;
    char pad8D[0xF];
    float flashTime;
    char padA0[8];
    char animationState[0x29];
    unsigned char arrivalMode;
    char padD2[6];
    float clock;
    char wobble[0x28];
    struct Moby *legs;
    struct Moby *target;
    char pad10C[4];
    float targetDistance;
} State;

typedef struct {
    void *navigation;
} Params;

typedef struct Moby {
    char pad00[0x30];
    Vec4 position;
    MobyClass *mobyClass;
    char pad44;
    unsigned char state;
    unsigned char mode;
    char pad47[0xD];
    Params *params;
    State *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
} Moby;

extern Tuning D_002447B8[2];
extern char D_00244810[];
extern float D_00244820[];

extern void func_1E50F0(Moby *moby);
extern int func_1A4788(Moby *a, Moby *b, float *time, float *direction);
extern void func_031D58(State *motion, Moby *moby, Tuning *tuning, float steer, float throttle);
extern void func_1F4D08(float *clock, int fast);
extern void func_1F4930(void *wobble);
extern void func_17BD70(Moby *moby);
extern int func_1D57E0(void *navigation, Moby *moby, Vec4 *out, Vec4 *goal);
extern void func_17C230(State *motion, Moby *moby, Vec4 *out, Vec4 *goal, Tuning *tuning, int flag);
extern void func_1E4C58(Moby *moby, int doit, void *config, float a, float b);
extern void func_177720(State *motion, Moby *moby, Vec4 *goal, Tuning *tuning, int flag);
extern int func_1D5BB8(void *navigation, Moby *moby);
extern int func_1D5C38(void *navigation, Moby *moby, void (*arrive)(Moby *, int), int mode);
extern void func_1E75B8(void *animation, Moby *moby, void *navigation, float speed);
extern void func_17C210(Moby *moby, int mode);

static __inline__ long CanBeRammed(Moby *target)
{
    long result;

    if (target->mobyClass->signature == 0x4AA2D49A)
        return target->state == 2;
    result = 0;
    if ((target->flags & 7) == 1) {
        int alive = target->state != 3;

        result = alive;
    }
    return result;
}

void func_17B508(Moby *moby)
{
    State *data = moby->data;
    Params *params = moby->params;
    int visible = (moby->flags & 0x200) == 0;
    Vec4 goal;

    data->legs->flags = (data->legs->flags & ~0x20) | (visible << 5);
    if (visible && data->ownsLegs)
        func_1E50F0(moby);

    if (moby->state == 3) {
        if (func_1A4788(moby, data->legs, &data->flashTime, D_00244820)) {
            moby->state = 0;
        } else {
            func_031D58(data, moby, D_002447B8, 0.0f, 0.0f);
            return;
        }
    } else {
        data->flashTime -= 1.0f;
    }

    func_1F4D08(&data->clock, 0);
    func_1F4930(data->wobble);
    if (moby->state == 0)
        func_17BD70(moby);

    switch (moby->state) {
    case 0: {
        Vec4 steer;

        func_1D57E0(params->navigation, moby, &goal, &data->target->position);
        func_17C230(data, moby, &steer, &goal, &D_002447B8[data->tuning], 0);
        func_1E4C58(moby, 0, D_00244810, steer.x, steer.y);
        break;
    }
    case 1: {
        Vec4 steer;

        func_1D57E0(params->navigation, moby, &goal, &data->target->position);
        func_17C230(data, moby, &steer, &goal, &D_002447B8[data->tuning], 1);
        func_1E4C58(moby, 0, D_00244810, steer.x, steer.y);
        moby->timer -= 1.0f;
        if ((data->target->flags & 6) || moby->timer <= 0.0f)
            moby->state = 0;
        break;
    }
    case 2:
        func_031D58(data, moby, &D_002447B8[data->tuning], 0.0f, 0.0f);
        break;
    case 4:
        func_1D57E0(params->navigation, moby, &goal, &data->target->position);
        func_177720(data, moby, &goal, D_002447B8, 0);
        if (moby->mode == 0 && !CanBeRammed(data->target))
            moby->state = 0;
        else if (moby->mode == 1 && !(data->target->state == 2 || data->target->state == 3))
            moby->state = 0;
        break;
    }

    if (data->targetDistance < 20.0f)
        func_1D5BB8(params->navigation, moby);
    func_1D5C38(params->navigation, moby, func_17C210, data->arrivalMode);
    func_1E75B8(data->animationState, moby, params->navigation, data->speed);
}
