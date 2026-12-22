/* RAC5 role
 * Symbol: func_15DF80
 * Name: SteerBotFlinger
 * Kind: descriptive
 * Subsystem: Moby classes / Bot flinger
 * Confidence: high
 * Behavior: Runs the pad control of the bot flinger. Button 0x1000 drops the
 *   loaded bot, sets state 6 and puts the player beside the machine. Otherwise
 *   the stick direction is taken relative to the camera, and three damped
 *   steps turn the heading toward it. The turn sound plays while the body is
 *   more than about eight degrees away from the wanted direction. The stick
 *   also changes the launch power, which stays between 1 and the stored
 *   maximum. The smoothed movement is added to the given vector. Button bits
 *   0x6000 set state 3 or 5 and return 0, else the result is 1.
 * Evidence: LEVEL_02_15DC30, LEVEL_02_15DDC8 and LEVEL_02_15DD28 call it
 *   with the word of pressed buttons. func_015258 reads the stick, func_0011D8
 *   returns the camera, and func_0872A0 and func_087408 start and stop the
 *   sound. The class comment is in LEVEL_02_15D9A8.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15DF80; one complete USA placement
 */

/* LEVEL_02.REL:0x15DF80 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float step;
} FrameTime;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSetting;

typedef struct {
    char pad_00[0x14];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
} Sound;

typedef struct {
    float leanSpeed_00;
    int loaded_04;
    char pad_08[4];
    float maxPower_0C;
    Vec3 moveSpeed_10;
    char pad_1C[4];
    Vec3 move_20;
    char pad_2C[4];
    Vec3 heading_30;
    char pad_3C[4];
    Vec3 headingSpeed_40;
    char pad_4C[0x54];
    float lean_A0;
    char pad_A4[0x18];
    float power_BC;
    char pad_C0[0x10];
    float lastPower_D0;
} Vars;

typedef struct {
    void *bot_00;
    char pad_04[0xF4];
    void *turnSound_F8;
} Links;

typedef struct {
    Matrix matrix_00;
    char pad_40[0x14];
    Vars *vars;
    Links *links;
} Object;

extern FrameTime D_00203F1C;
extern Sound *D_00209234;
extern Matrix D_0022CD40;
extern Vec3 D_0022CDF8;
extern Vec3 D_00233038;
extern SpringSetting D_00233048;
extern SpringSetting D_00233058;
extern SpringSetting D_00233078;
extern SpringSetting D_00233098;
extern Matrix D_0024C650;

extern float fabsf(float x);
extern float sqrtf(float x);
extern Matrix *func_0011D8(void);
extern float func_015258(Vec3 *direction, unsigned short pad);
extern void func_037288(Object *object, Vec3 *velocity, float time);
extern void func_0872A0(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_087408(void *sound);
extern void func_08E718(unsigned int buttons);
extern void func_15D640(Object *object, unsigned char state);
extern int func_15F820(void);
extern void func_160770(Object *object, int flag);

static __inline__ const int *MinInt(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ int CountSteps(void)
{
    int frames = (int)(D_00203F1C.step * 59.998802f);
    int maximum = 2;

    return *MinInt(&frames, &maximum);
}

static __inline__ void StepSpring(const SpringSetting *setting, float *value, float target, float *speed,
                                  float stiffness)
{
    float damping = setting->damping;
    float limit = setting->limit;
    int count = CountSteps();
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *speed * damping;

        *speed = next;
        if (next > limit)
            *speed = limit;
        else if (next < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

static __inline__ void Spring(const SpringSetting *setting, float *value, float target, float *speed)
{
    StepSpring(setting, value, target, speed, setting->stiffness);
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void ScaleBy(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(length < 2.384185791015625e-07f)) {
        length = sqrtf(length);
        scale = 1.0f / length;
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length2(float x, float y)
{
    return Sqrt(x * x + y * y);
}

static __inline__ int IsTurned(const Vec3 *flat, const Vec3 *forward)
{
    return flat->x * forward->x + flat->y * forward->z < 0.99f;
}

static __inline__ void StartSound(Object *object, Sound *sound, void **handle)
{
    if (sound != 0)
        func_0872A0(object, sound, handle, 0, 0, 0, 0, 1,
                    sound->field_14, sound->field_18, sound->field_1C, sound->field_20);
}

static __inline__ void UpdateTurnSound(Object *object, int turned)
{
    Links *links = object->links;

    if (turned) {
        if (links->turnSound_F8 == 0)
            StartSound(object, D_00209234, &links->turnSound_F8);
    } else if (links->turnSound_F8 != 0) {
        func_087408(links->turnSound_F8);
    }
}

static __inline__ void Increase(float *value, float amount)
{
    *value += amount;
}

static __inline__ int IsNearZero(float value)
{
    return fabsf(value) <= 1.0e-5f;
}

static __inline__ const Matrix *GetCamera(void)
{
    return func_0011D8() ? func_0011D8() : &D_0022CD40;
}

int func_15DF80(Object *object, Vec3 *velocity, unsigned int buttons, int aiming)
{
    Vars *vars = object->vars;
    Links *links = object->links;
    Vec3 direction;
    Vec3 move;
    Vec3 flat; /* level direction, its z value is kept in y */
    const Matrix *camera;
    float amount;
    float low;
    float inverse;

    if (buttons & 0x1000) {
        Matrix *player;

        func_15D640(object, 6);
        func_08E718(2);
        if (links->bot_00 != 0) {
            Negate(&direction, (Vec3 *)&object->matrix_00.forward);
            ScaleBy(&direction, 0.10000002f);
            func_037288(object, &direction, 0.0f);
        }
        func_160770(object, 1);
        player = &D_0024C650;
        Add((Vec3 *)&player->position, (Vec3 *)&object->matrix_00.position, &D_00233038);
        return 0;
    }
    amount = func_015258(&direction, 0x10);
    camera = GetCamera();
    if ((unsigned char)IsNearZero(amount)) {
        direction.x = 0.0f;
        direction.z = 1.0f;
    }
    Copy(&move, (Vec3 *)&camera->forward);
    AddScaled(&move, (Vec3 *)&camera->right, -direction.x * amount);
    move.y = 0.2f;
    Normalize(&move);
    if (aiming) {
        StepSpring(&D_00233058, &vars->heading_30.x, move.x, &vars->headingSpeed_40.x, 0.04f);
        Spring(&D_00233078, &vars->heading_30.y, move.y > -0.2f ? move.y : -0.2f, &vars->headingSpeed_40.y);
        StepSpring(&D_00233058, &vars->heading_30.z, move.z, &vars->headingSpeed_40.z, 0.04f);
    } else {
        Spring(&D_00233058, &vars->heading_30.x, move.x, &vars->headingSpeed_40.x);
        Spring(&D_00233078, &vars->heading_30.y, move.y, &vars->headingSpeed_40.y);
        Spring(&D_00233058, &vars->heading_30.z, move.z, &vars->headingSpeed_40.z);
    }
    Normalize(&vars->heading_30);
    object->matrix_00.forward.x = vars->heading_30.x;
    object->matrix_00.forward.y = 0.0f;
    object->matrix_00.forward.z = vars->heading_30.z;
    Normalize((Vec3 *)&object->matrix_00.forward);
    inverse = 1.0f / Length2(move.x, move.z);
    flat.x = inverse * move.x;
    flat.y = inverse * move.z;
    UpdateTurnSound(object, IsTurned(&flat, (Vec3 *)&object->matrix_00.forward));
    object->matrix_00.right.x = object->matrix_00.forward.z;
    object->matrix_00.right.y = 0.0f;
    object->matrix_00.right.z = -object->matrix_00.forward.x;
        Spring(&D_00233098, &vars->lean_A0, 2.0f, &vars->leanSpeed_00);
    vars->lastPower_D0 = vars->power_BC;
    Increase(&vars->power_BC, direction.z * 0.08f * amount);
    low = 1.0f;
    vars->power_BC = *ClampRef(&vars->power_BC, &low, &vars->maxPower_0C);
    if (((int (*)(Vars *vars))func_15F820)(vars)) {
        move.y = 0.0f;
        Scale(&move, (Vec3 *)&object->matrix_00.forward, 0.10000001f);
    } else {
        Copy(&move, &D_0022CDF8);
    }
        Spring(&D_00233048, &vars->move_20.x, move.x, &vars->moveSpeed_10.x);
        Spring(&D_00233048, &vars->move_20.y, move.y, &vars->moveSpeed_10.y);
        Spring(&D_00233048, &vars->move_20.z, move.z, &vars->moveSpeed_10.z);
    Add(velocity, velocity, &vars->move_20);
    if (!aiming && (buttons & 0x6000) && vars->loaded_04) {
        func_15D640(object, 3);
        return 0;
    }
    if (aiming && (buttons & 0x6000)) {
        func_15D640(object, 5);
        return 0;
    }
    return 1;
}
