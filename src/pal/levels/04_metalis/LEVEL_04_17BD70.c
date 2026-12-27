/* RAC5 role
 * Symbol: func_17BD70
 * Name: ChooseRamTarget
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyRamTorso
 * Confidence: high
 * Behavior: Chooses the target of the ramming enemy. A target that was
 *   rammed last is left out until its frame counter runs out. A fast enemy
 *   looks for the nearest target within a cone in front at any distance. A
 *   slow one keeps a minimum distance of 100 and looks first in that cone,
 *   then in any direction. When nothing is found a fallback decides, and it
 *   may end the routine. When the target is close, one of two checks can
 *   replace it by an obstacle on the way, which starts the ramming state 4
 *   with mode 1 or 0.
 * Evidence: The caller is EnemyRamTorso::update in state 0. func_1D5470
 *   returns the nearest slot in a distance and cosine range, func_17BCC8 is
 *   the fallback that sets state 2, and func_1D63B8 and func_1D60A8 return
 *   another target by distance bands. The meaning of the two modes is not
 *   established.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x17D0A0
 */

/* LEVEL_04.REL:0x17D0A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Navigation;
struct Target;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    struct Target *target;
} Candidate;

typedef struct {
    float speed;
    char pad04[0x104];
    struct Target *target;
    struct Target *excluded;
    float target_distance;
    char pad114[4];
    unsigned short excluded_frames;
} State;

typedef struct {
    struct Navigation *navigation;
} Params;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char mode;
    char pad47[0xD];
    Params *params;
    State *data;
} Moby;

extern float D_00243710[];

extern Candidate *func_1D5470(struct Navigation *navigation, Moby *moby, Vec4 *position, float *distance, float low, float high, float cosine_low, float cosine_high, struct Target *excluded);
extern int func_17BCC8(Moby *moby);
extern struct Target *func_1D63B8(struct Navigation *navigation, Vec4 *position, struct Target *previous, struct Target *target, float distance);
extern struct Target *func_1D60A8(struct Navigation *navigation, Vec4 *position, struct Target *previous, struct Target *target, float *limits);

static __inline__ struct Target *FindTarget(Params *params, Moby *moby, State *data, float low, float cosine)
{
    Candidate *candidate = func_1D5470(params->navigation, moby, &moby->position, 0, low, 1.0000000150474662e+30f, cosine, 1.000100016593933f, data->excluded);

    return candidate != 0 ? candidate->target : 0;
}

void func_17BD70(Moby *moby)
{
    State *data = moby->data;
    Params *params = moby->params;
    struct Target *previous;
    struct Target *next;

    if (data->excluded != 0) {
        data->excluded_frames--;
        if (data->excluded_frames == 0) {
            data->excluded = 0;
        }
    }
    previous = data->target;
    if (data->speed >= (0.1666666716337204f * STEP)) {
        data->target = FindTarget(params, moby, data, 0.0f, 0.9238795042037964f);
        if (data->target == 0) {
            if (!func_17BCC8(moby)) {
                return;
            }
        }
    } else {
        data->target = FindTarget(params, moby, data, 100.0f, 0.9238795042037964f);
        if (data->target == 0) {
            data->target = FindTarget(params, moby, data, 100.0f, -1.000100016593933f);
            if (data->target == 0) {
                if (!func_17BCC8(moby)) {
                    return;
                }
            }
        }
    }
    next = func_1D63B8(params->navigation, &moby->position, previous, data->target, data->target_distance / 20.0f);
    if (next != 0) {
        data->target = next;
        moby->state = 4;
        moby->mode = 1;
    } else {
        next = func_1D60A8(params->navigation, &moby->position, previous, data->target, D_00243710);
        if (next != 0) {
            data->target = next;
            moby->mode = 0;
            moby->state = 4;
        }
    }
}
