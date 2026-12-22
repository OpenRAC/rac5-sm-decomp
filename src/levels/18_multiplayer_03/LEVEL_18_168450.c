/* RAC5 role
 * Symbol: func_168450
 * Name: SteerMannedObject
 * Kind: descriptive
 * Subsystem: Gameplay / Vehicles and turrets
 * Confidence: medium
 * Behavior: Steers an object that a player controls. It reads a sideways and
 *   an up-down value from buttons or from the stick, and turns the object's
 *   flat facing toward the operator's facing plus the sideways input with a
 *   damped spring. It limits the wanted tilt to -0.6 and 0.4 and moves the
 *   tilt with a second spring. It starts a positional sound while the object
 *   turns and stops it when the turn value is near 0.
 * Evidence: func_072D30 stops the positional sound that func_072BC8 stores
 *   in the state. The accepted caller runs this function only while the object
 *   is in its occupied state 1. What the object is and the meaning of the test
 *   func_018220(6) are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x168450; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x168450 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    Vec3 right;
    char pad0C[0x14];
    Vec3 forward;
} Operator;

typedef struct {
    Operator *operator;
    char *sound;
    char pad08[4];
    float turn_x;
    float turn_z;
    char pad14[0x14];
    float tilt;
    float tilt_speed;
} State;

typedef struct {
    Vec3 right;
    char pad0C[0x14];
    Vec3 forward;
    char pad2C[0x2C];
    State *state;
} Object;

typedef struct {
    char pad00[0x10];
    float turn;
    unsigned int buttons;
    char pad18[4];
    float stick_x;
    float stick_y;
} Input;

typedef struct {
    char pad00[0x14];
    float a;
    float b;
    float c;
    float d;
} SoundConfig;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

extern float D_0019C1A4;
extern Spring D_001D72C8;
extern Spring D_001D72F8;
extern SoundConfig *D_001BF580;

extern float sqrtf(float x);
extern int func_018220(int value);
extern unsigned int func_0791B0(int value);
extern unsigned int func_0791E8(int value);
extern void func_072BC8(Object *object, SoundConfig *config, char **handle, int a, int b, int c, int d, int e, float f0, float f1, float f2, float f3);
extern void func_072D30(char *record);
extern void func_036608(Operator *operator);
extern unsigned int func_078E48(int mode);
extern void func_168CE8(Object *object, Operator *operator);

static __inline__ int IsZero(float x)
{
    return __builtin_fabsf(x) <= 9.999999747378752e-06f;
}

static __inline__ const int *MinInt(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ const float *Clamp(const float *value, const float *lo, const float *hi)
{
    if (*value < *lo)
        return lo;
    if (*hi < *value)
        return hi;
    return value;
}

static __inline__ int FrameCount(void)
{
    int frames = (int)(D_0019C1A4 * 59.998802185058594f);
    int most = 2;

    return *MinInt(&frames, &most);
}

static __inline__ void Update(float *position, float target, float *speed, const Spring *spring)
{
    int count = FrameCount();
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int i;

    for (i = 0; i < count; i++) {
        *speed = (target - *position) * stiffness - *speed * damping;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *position += *speed;
    }
}

static __inline__ void NormalizeFlat(Vec3 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 2.384185791015625e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

void func_168450(Object *object, Input *input, float elapsed)
{
    State *state;
    Operator *operator;
    float side;
    float lift;
    Vec2 target;
    float tilt;
    unsigned char still;

    if (func_018220(6))
        return;
    state = object->state;
    operator = state->operator;
    side = 0.0f;
    lift = 0.0f;
    if (func_0791B0(input->buttons))
        side = 1.0f;
    if (func_0791E8(input->buttons))
        side -= 1.0f;
    if (side == 0.0f)
        side = input->stick_x;
    if (input->buttons & 0x10)
        lift = 1.0f;
    if (input->buttons & 0x40)
        lift -= 1.0f;
    if (lift == 0.0f)
        lift = input->stick_y;
    target.x = operator->forward.x;
    target.z = operator->forward.z;
    still = IsZero(input->turn);
    if (!still) {
        float amount = input->turn * side;

        target.x += operator->right.x * amount;
        target.z += operator->right.z * amount;
        if (D_001BF580 != 0 && state->sound == 0)
            func_072BC8(object, D_001BF580, &state->sound, 0, 0, 0, 0, 1, D_001BF580->a, D_001BF580->b, D_001BF580->c, D_001BF580->d);
    } else if (state->sound != 0) {
        func_072D30(state->sound);
        state->sound = 0;
    }
    Update(&object->forward.x, target.x, &state->turn_x, &D_001D72C8);
    Update(&object->forward.z, target.z, &state->turn_z, &D_001D72C8);
    NormalizeFlat(&object->forward);
    object->forward.y = 0.0f;
    object->right.x = object->forward.z;
    object->right.y = 0.0f;
    object->right.z = -object->forward.x;
    {
        float lo = -0.6000000238418579f;
        float hi = 0.4000000059604645f;

        tilt = state->tilt + lift * 6.0f * elapsed;
        tilt = *Clamp(&tilt, &lo, &hi);
    }
    Update(&state->tilt, tilt, &state->tilt_speed, &D_001D72F8);
    func_036608(state->operator);
    if (func_078E48(0x10) & 0x1000)
        func_168CE8(object, state->operator);
}
