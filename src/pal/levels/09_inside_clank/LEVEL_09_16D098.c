/* RAC5 role
 * Symbol: func_16D098
 * Name: UpdateGrindrailGate
 * Kind: descriptive
 * Subsystem: Level objects / Grind-rail gate
 * Confidence: high
 * Behavior: Per-frame update of the gate. It queues the draw callback for
 *   the object, adds a step to the fade value and to the target of the opening
 *   and keeps both between 0 and 1. It then moves the opening toward its
 *   target with a damped spring that uses a precomputed decay factor, and
 *   advances the rotation and scroll animations from a table.
 * Evidence: The body is GrindrailGate::update in the class table.
 *   func_07D678 appends the object and the callback func_16CEF0 to a list,
 *   func_1B9D28 steps rotation vectors and texture offsets, and D_0037D5D8 is
 *   set to exp(-2/3) by LEVEL_03 0x179AF0, the decay of the spring for one
 *   frame.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x16E410
 */

/* LEVEL_09.REL:0x16E410 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float value;
    float speed;
    float target;
} Spring;

typedef struct {
    char pad_00[0x14];
    float fade;
    float fade_step;
    Spring opening;
    float target_step;
    char pad_2C[0xC];
    char spin[0x28];
    char scroll[1];
} State;

typedef struct {
    char pad_00[0x58];
    State *state;
} Object;

extern float D_0037D5D8;
extern char D_001F1768[];

extern void func_16CEF0(void *object);
extern int func_07D678(unsigned int first, unsigned int second, unsigned int third);
extern void func_1B9D28(char *a, char *b, char *c);

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

static __inline__ float Clamp01(float value)
{
    float lo = 0.0f;
    float hi = 1.0f;

    return *Clamp(&value, &lo, &hi);
}

static __inline__ void Ease(float *value, float *speed, float target, float rate, float decay)
{
    float offset = *value - target;
    float moved = (*speed + offset * rate) * decay;
    float next = moved + offset * decay;

    *value = next + target;
    *speed = moved - next * rate;
}

static __inline__ void StepSpring(Spring *spring, float rate, float decay)
{
    Ease(&spring->value, &spring->speed, spring->target, rate, decay);
}

void func_16D098(Object *object)
{
    State *state = object->state;

    func_07D678((unsigned int)object, (unsigned int)func_16CEF0, 1);
    state->fade = Clamp01(state->fade + state->fade_step);
    state->opening.target = Clamp01(state->opening.target + state->target_step);
    StepSpring(&state->opening, (0.6666667f * STEP), D_0037D5D8);
    func_1B9D28(state->spin, state->scroll, D_001F1768);
}
