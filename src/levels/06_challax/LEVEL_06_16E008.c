/* RAC5 role
 * Symbol: func_16E008
 * Name: AimTorsoAtPlayer
 * Kind: descriptive
 * Subsystem: Enemies / Heavy torso
 * Confidence: high
 * Behavior: Sets the extra rotation in the state of a heavy torso actor. In
 *   mode 12 it takes the player position from func_018B30, builds the unit
 *   direction to it on the ground plane, measures the angle to the actor's
 *   forward axis with func_11A070, makes the angle negative when func_014338
 *   reports the other side, and stores the rotation around D_00206D18 with
 *   func_1198C8. In other modes it stores the identity rotation. Returns
 *   nothing.
 * Evidence: The activate callback of HeavyTorso01 at LEVEL_06:0x16BD98
 *   installs this function as the rotation hook of the animation player.
 *   func_1198C8 and func_11A070 are the axis-angle and angle routines used
 *   elsewhere in the level. The meaning of mode 12 is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x16E008; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x16E008 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x38];
    Vec4 rotation;
} State;

typedef struct {
    char pad_00[0x20];
    Vec4 forward;
    Vec4 position;
    char pad_40[0x05];
    unsigned char mode;
    char pad_46[0x12];
    State *state;
} Actor;

extern Vec4 D_00206D18;

extern void *memset(void *destination, int value, int size);
extern float sqrtf(float x);
extern void func_018B30(Vec4 *position);
extern float func_11A070(const Vec4 *a, const Vec4 *b, int normalized);
extern int func_014338(const Vec4 *forward, const Vec4 *direction);
extern void func_1198C8(Vec4 *rotation, float angle, const Vec4 *axis);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void NormalizeFlat(Vec4 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (scale < 2.384185791015625e-7f) {
        return;
    }
    length = Sqrt(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static inline void Set(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void func_16E008(Actor *actor)
{
    State *state = actor->state;

    if (actor->mode == 12) {
        Vec4 player;
        Vec4 direction;
        float angle;

        memset(&player, 0, sizeof(player));
        func_018B30(&player);
        memset(&direction, 0, sizeof(direction));
        direction.x = player.x - actor->position.x;
        direction.z = player.z - actor->position.z;
        NormalizeFlat(&direction);
        angle = func_11A070(&direction, &actor->forward, 1);
        if (!func_014338(&actor->forward, &direction)) {
            angle = -angle;
        }
        func_1198C8(&state->rotation, angle, &D_00206D18);
    } else {
        Set(&state->rotation, 0.0f, 0.0f, 0.0f, 1.0f);
    }
}
