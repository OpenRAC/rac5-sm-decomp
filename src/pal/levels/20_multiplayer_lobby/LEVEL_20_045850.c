/* RAC5 role
 * Symbol: func_045850
 * Name: UpdateHoverCharacter
 * Kind: inferred
 * Subsystem: Hero / Vehicle state
 * Confidence: medium
 * Behavior: Steps the height of the object toward a target with a damped,
 *   speed-limited spring for up to two simulation steps and writes the result
 *   to the position. It then runs three states: 0 starts moving when the stick
 *   value is nonzero, 1 plays the movement effects and follows the ground
 *   height, and the attack buttons start state 2, which ends in an action
 *   after 0.2 of its animation.
 * Evidence: func_042A18 starts animations 0x24, 0x25 and 0x26 with a blend
 *   time for each state change, func_0C8840 emits the same two effects as the
 *   start routine at LEVEL_16:0x04BF10, and func_03FB58 returns the height of
 *   the ground below. D_00104194 selects the button mask by control mode. The
 *   names of the states and of the fields written at the end are unknown.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x045900
 */

/* LEVEL_20.REL:0x045900 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    int control_mode;
} Settings;

typedef struct {
    char pad_00[0x48];
    void *animation;
} Model;

typedef struct {
    char pad_00[0x18];
    int pressed;
} Input;

typedef struct {
    char pad_000[0x30];
    Vec3 position;
    char pad_03C[0x84];
    Input input;
    char pad_0DC[0x26];
    short aim_state;
    char pad_104[4];
    unsigned short state;
    unsigned short next_state;
    char pad_10C[0x1C];
    int field_128;
    int field_12C;
    char pad_130[0x10];
    float field_140;
    char pad_144[0x24];
    int field_168;
    char pad_16C[0x4C];
    float field_1B8;
    char pad_1BC[0x84];
    float stick;
    char pad_244[0x98];
    float height;
    float target_height;
    float height_speed;
    char pad_2E8[4];
    float damping;
    float max_speed;
    char pad_2F4[0x2A8];
    Model *model;
    char pad_5A0[0x3C0];
    long flags;
    char pad_968[0x130];
    float attack_timer;
} Object;

extern float D_000FD40C;
extern Settings *D_00104194;
extern unsigned int D_001041C4;
extern int D_001049CC;
extern int D_001049D0;
extern float D_00123EB8;
extern char D_00143010[];
extern char D_00143060[];

extern void func_045708(Object *object);
extern void func_045788(Object *object);
extern unsigned int func_0F9448(float value);
extern int func_042A18(Object *object, int animation, int mode, int enabled, float blend, float time);
extern void func_03EB30(Object *object);
extern void func_0C8840(int sound, Vec3 *position, char *data, float low, float high);
extern int func_03FB58(Object *object, float up, float down, float *bottom, float *top, int *kind,
                       int flags);
extern int func_067DF0(void *animation);
extern float func_05EB30(Model *model);

static inline const unsigned int *MinRef(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline unsigned int Min(unsigned int a, unsigned int b)
{
    return *MinRef(&a, &b);
}

static inline void Store(float *out, float value)
{
    *out = value;
}

void func_045850(Object *object)
{
    Input *input = &object->input;
    float *height = &object->height;
    float *speed = &object->height_speed;
    float target;
    float damping;
    float limit;
    float stiffness;
    unsigned int steps;
    unsigned int i;
    int pressed;

    object->flags |= 0x10000000000L;
    func_045708(object);
    pressed = input->pressed;
    func_045788(object);
    target = object->target_height;
    damping = object->damping;
    limit = object->max_speed;
    stiffness = 0.01f;
    steps = Min(func_0F9448(D_000FD40C * 59.998802185058594f), 2);
    for (i = 0; i < steps; i++) {
        float next = *speed + ((target - *height) * stiffness - *speed * damping);

        *speed = next;
        if (limit < next)
            *speed = limit;
        else if (next < -limit)
            *speed = -limit;
        *height = *height + *speed;
    }
    Store(&object->position.y, object->height);
    if ((D_00104194->control_mode == 2 ? (pressed & 0x4100) : (pressed & 0x4000))
        && object->attack_timer == 0.0f && object->state < 2) {
        object->state = 2;
        object->next_state = 2;
        func_042A18(object, 0x25, 0, 1, 0.2f, 0.0f);
    }
    if (object->state == 0) {
        if (object->stick != 0.0f) {
            object->state = 1;
            object->next_state = 1;
            func_042A18(object, 0x26, 0, 1, 0.3f, 0.0f);
        }
    }
    if (object->state == 1) {
        Vec3 *position = &object->position;
        float range = 1.0471975803375244f;

        func_03EB30(object);
        func_0C8840(D_001049CC, position, D_00143010, 0.5235987901687622f, range);
        if ((D_001041C4 % 3) == 0)
            func_0C8840(D_001049D0, position, D_00143060, range, 1.483529806137085f);
        if (object->stick == 0.0f) {
            object->state = 0;
            object->next_state = 0;
            func_042A18(object, 0x24, 0, 1, 0.4f, 0.0f);
        } else {
            float bottom = 0.0f;
            float top = 0.0f;
            int kind;
            int hit = func_03FB58(object, 1000.0f, 2.0f, &bottom, &top, &kind, 0);

            if (kind == 2) {
                object->target_height = top;
                if (hit == 0) {
                    if (top - bottom < D_00123EB8)
                        object->aim_state = 0;
                }
            } else if (hit == 0) {
                object->aim_state = 0;
            }
        }
    }
    if (object->state == 2) {
        if (func_067DF0(object->model->animation) == 0) {
            if (0.2f < func_05EB30(object->model)) {
                object->attack_timer = 2.00003981590271f;
                object->aim_state = 0x1D;
                object->field_140 = 1000.0f;
                object->field_168 = 1;
                object->field_128 = 0;
                object->field_12C = 0;
                object->field_1B8 = (0.34f * STEP);
            }
        }
    }
}
