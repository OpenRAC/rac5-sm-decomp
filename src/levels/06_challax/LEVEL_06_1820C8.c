/* RAC5 role
 * Symbol: func_1820C8
 * Name: AimMedicTurret
 * Kind: descriptive
 * Subsystem: Objects / Medic turret
 * Confidence: high
 * Behavior: Aim callback of the medic turret. In state 2 and above, with a
 *   chosen target, it builds a rotation about a fixed axis from the height
 *   difference and the horizontal distance to the target; otherwise it uses
 *   the identity. Each of the four components of the stored rotation then
 *   follows with a damped spring whose speed is limited, in at most two steps
 *   per frame.
 * Evidence: LEVEL_06:0x17FDB0 (ActivateMedicTurret) stores this function in
 *   the callback table of the object. func_1198C8 writes a rotation from an
 *   angle and the axis D_00206D08, and D_00211C40 holds the three spring
 *   values. The code passes the result of tanf as the angle.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1820C8; one complete USA placement
 */

/* LEVEL_06.REL:0x1820C8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Object Object;

typedef struct {
    char pad00[0x10];
    Object *targets[8];
    int pad30;
    signed char chosen;
    char pad35[3];
    Vec4 pitch;
    char pad48[0x4C];
    float height;
    Vec4 pitch_speed;
} Info;

struct Object {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    Info *info;
};

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern float D_001DE19C;
extern float D_00206D08[];
extern SpringSettings D_00211C40;

extern float sqrtf(float x);
extern float tanf(float x);
extern void func_1198C8(float angle, float *orientation, float *axis);

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline int GetSteps(void)
{
    int most = 2;
    int steps = (int)(D_001DE19C * 59.998802f);

    return *Min(&steps, &most);
}

static inline void Spring(float *value, float *speed, float target, const SpringSettings *settings)
{
    int steps = GetSteps();
    float stiffness = settings->stiffness;
    float damping = settings->damping;
    float limit = settings->limit;
    int i;

    for (i = 0; i < steps; i++) {
        *speed = (target - *value) * stiffness - *speed * damping;
        if (*speed > limit) {
            *speed = limit;
        } else if (*speed < -limit) {
            *speed = -limit;
        }
        *value += *speed;
    }
}

static inline void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void func_1820C8(Object *object)
{
    Info *info = object->info;
    Object *target = info->targets[info->chosen];
    Vec4 pitch;

    if (object->state >= 2 && info->chosen != -1 && target != 0) {
        Vec4 aim;
        float rise;
        float distance;

        rise = info->height - target->position.y;
        aim.x = target->position.x - object->position.x;
        aim.z = target->position.z - object->position.z;
        distance = sqrtf(aim.x * aim.x + aim.z * aim.z);
        Scale(&aim, &object->forward, distance);
        func_1198C8(tanf(rise / distance), &pitch.x, D_00206D08);
    } else {
        pitch.x = 0.0f;
        pitch.y = 0.0f;
        pitch.z = 0.0f;
        pitch.w = 1.0f;
    }
    Spring(&info->pitch.x, &info->pitch_speed.x, pitch.x, &D_00211C40);
    Spring(&info->pitch.y, &info->pitch_speed.y, pitch.y, &D_00211C40);
    Spring(&info->pitch.z, &info->pitch_speed.z, pitch.z, &D_00211C40);
    Spring(&info->pitch.w, &info->pitch_speed.w, pitch.w, &D_00211C40);
}
