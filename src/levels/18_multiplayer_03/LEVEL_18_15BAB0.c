/* RAC5 role
 * Symbol: func_15BAB0
 * Name: UpdateMannedTurret
 * Kind: descriptive
 * Subsystem: Multiplayer / Turret
 * Confidence: high
 * Behavior: Steers a manned turret for one frame while its control record is
 *   not locked. Buttons or the stick give a turn and a tilt input. Turning
 *   moves the wanted direction sideways and starts the turn sound, no input
 *   stops it. The horizontal direction follows the wanted one with a damped
 *   spring and is normalized, and is reset to the old one when it leaves the
 *   arc allowed for the team. The tilt angle is limited by a range that
 *   depends on that direction and follows with a spring. Then the player is
 *   refreshed, and the release button detaches the player.
 * Evidence: func_15B878 is the release step that clears the control record
 *   and drops the same sound handle, called when bit 12 of the pressed buttons
 *   is set. func_0791B0 and func_0791E8 test a button bit that depends on the
 *   control setup. D_001D63C8 and D_001D63B8 are the two arc directions chosen
 *   by the team byte, D_001D63A8 and D_001D6398 hold spring settings, and
 *   D_001BF250 is the sound record handed to func_072BC8.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15BAB0; one complete USA placement
 */

/* LEVEL_18.REL:0x15BAB0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec2 {
    float x, z;
} Vec2;

typedef struct SpringSettings {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct Sound {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Voice Voice;
typedef struct Player Player;

typedef struct Input {
    char pad_00[0x10];
    float turn_speed;
    int buttons;
    char pad_18[4];
    float stick_x;
    float stick_y;
} Input;

typedef struct Base {
    char pad_00[0x18];
    unsigned char team;
} Base;

typedef struct Control {
    Player *player;
    char pad_004[0x168];
    float tilt;
    char pad_170[0xC];
    float turn_rate_x;
    float turn_rate_z;
    float tilt_rate;
    char pad_188[3];
    unsigned char locked;
    char pad_18C[0x14];
    Voice *voice;
} Control;

typedef struct Turret {
    Vec3 right;
    float w0C;
    Vec3 up;
    float w1C;
    Vec3 forward;
    float w2C;
    char pad_30[0x24];
    Base *base;
    Control *control;
} Turret;

extern float D_0019C1A4;
extern Sound *D_001BF250;
extern SpringSettings D_001D6398;
extern SpringSettings D_001D63A8;
extern Vec3 D_001D63B8;
extern Vec3 D_001D63C8;

extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int func_0791B0(int buttons);
extern unsigned int func_0791E8(int buttons);
extern void func_072BC8(void *owner, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char prio,
                        int b0, float volume, float pitch, float near, float far);
extern void func_072D30(Voice *voice);
extern void func_036608(Player *player);
extern int func_078E48(int index);
extern void func_15B878(Turret *o, Player *player);

static inline long IsZero(float x)
{
    unsigned char zero = fabsf(x) <= 1e-05f;

    return zero;
}

static inline const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline const float *ClampRef(const float *x, const float *low, const float *high)
{
    return *x < *low ? low : *high < *x ? high : x;
}

static inline float Clamp(const float *x, float low, float high)
{
    return *ClampRef(x, &low, &high);
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Flat(Vec2 *d, const Vec3 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Spring(float *value, float target, float *rate, float stiffness, float damping, float limit)
{
    int steps = (int)(D_0019C1A4 * 59.998802f);
    int most = 2;
    int count = *MinRef(&steps, &most);

    if (count > 0) {
        do {
            float step = (target - *value) * stiffness - *rate * damping;

            *rate = step;
            if (step > limit)
                *rate = limit;
            else if (step < -limit)
                *rate = -limit;
            *value += *rate;
        } while (--count);
    }
}

static inline void Flatten(Vec3 *v)
{
    float length = v->x * v->x + v->z * v->z;

    if (!(length < 2.3841858e-07f)) {
        length = 1.0f / sqrtf(length);
        v->x = length * v->x;
        v->z = length * v->z;
    }
}

void func_15BAB0(Turret *o, Input *input, float dt)
{
    Vec2 target;
    Vec3 old;
    Control *control = o->control;
    Base *base = o->base;
    float move;
    float tilt;
    float sign;
    float dot;
    float limit;
    float range;
    float angle;
    float x;

    if (!control->locked) {
        tilt = 0.0f;
        move = 0.0f;
        if (func_0791B0(input->buttons))
            move = 1.0f;
        if (func_0791E8(input->buttons))
            move -= 1.0f;
        if (move == 0.0f)
            move = input->stick_x;
        if (input->buttons & 0x10)
            tilt = 1.0f;
        if (input->buttons & 0x40)
            tilt -= 1.0f;
        if (tilt == 0.0f)
            tilt = input->stick_y;
        Copy(&old, &o->forward);
        Flat(&target, &o->forward);
        if (!IsZero(input->turn_speed)) {
            float step = input->turn_speed * move;

            target.x += o->right.x * step;
            target.z += o->right.z * step;
            if (D_001BF250 != 0 && control->voice == 0)
                func_072BC8(o, D_001BF250, &control->voice, 0, 0, 0, 0, 1, D_001BF250->volume, D_001BF250->pitch,
                            D_001BF250->near, D_001BF250->far);
        } else if (control->voice != 0) {
            func_072D30(control->voice);
            control->voice = 0;
        }
        Spring(&o->forward.x, target.x, &control->turn_rate_x, D_001D63A8.stiffness, D_001D63A8.damping,
               D_001D63A8.limit);
        Spring(&o->forward.z, target.z, &control->turn_rate_z, D_001D63A8.stiffness, D_001D63A8.damping,
               D_001D63A8.limit);
        Flatten(&o->forward);
        o->forward.y = 0.0f;
        sign = 1.0f;
        if (base->team == 0) {
            dot = Dot(&o->forward, &D_001D63C8);
            x = o->forward.x;
        } else {
            dot = Dot(&o->forward, &D_001D63B8);
            x = o->forward.x;
            sign = -1.0f;
        }
        if ((o->forward.z * D_001D63C8.x - x * D_001D63C8.z) * sign > 0.0f)
            limit = 0.3f;
        else
            limit = base->team == 0 ? 0.45f : 0.5f;
        if (dot < limit) {
            dot = limit;
            Copy(&o->forward, &old);
        }
        range = dot - limit;
        range /= 1.0f - limit;
        o->right.x = o->forward.z;
        o->right.y = 0.0f;
        o->right.z = -o->forward.x;
        angle = control->tilt;
        angle += tilt * 2.0f * dt;
        range = Clamp(&range, 0.0f, 1.0f);
        angle = Clamp(&angle, range * (-0.4f - -0.32f) + -0.32f, 0.05f);
        Spring(&control->tilt, angle, &control->tilt_rate, D_001D6398.stiffness, D_001D6398.damping, D_001D6398.limit);
    }
    func_036608(control->player);
    if (func_078E48(0x10) & 0x1000)
        func_15B878(o, control->player);
}
