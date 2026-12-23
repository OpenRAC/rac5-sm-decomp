/* RAC5 role
 * Symbol: func_04E3B8
 * Name: UpdateRideLean
 * Kind: inferred
 * Subsystem: Hero / Vehicle pose
 * Confidence: medium
 * Behavior: Runs the shared update and then, while the actor has a vehicle,
 *   steers three damped springs: two from the stick value, a lean of up to 15
 *   and a bank of up to 30, and one from the slope of the movement. They
 *   return to zero outside pose mode 20. It builds the rotation of the pose
 *   from the three angles and normalizes it.
 * Evidence: func_0E8AF0 builds a rotation from an axis and an angle and
 *   func_0E8648 multiplies two rotations. The springs in D_001810A8 use the
 *   same frame time D_00143F04 and step count as LEVEL_01:0x015F38. That the
 *   field at 0x59C is a vehicle is inferred from the use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x04E3B8, LEVEL_21.REL + 0x04E3B8; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x04E3B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    float angle;
    float pad04;
    float velocity;
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    char pad00[0x50];
    float stick;
    char pad54[0x68 - 0x54];
    float slope;
    char pad6C[0x98 - 0x6C];
    Spring lean;
    Spring bank;
    Spring pitch;
} Control;

typedef struct {
    int mode;
    char pad04[0x34 - 0x04];
    Quat rotation;
} Pose;

typedef struct {
    char pad000[0x108];
    unsigned short state;
    char pad10A[0x210 - 0x10A];
    Vec3 movement;
    char pad21C[0x36C - 0x21C];
    Pose pose;
    char pad3B0[0x59C - 0x3B0];
    void *vehicle;
} Actor;

typedef struct {
    char pad00[0xE4];
    Actor *actor;
} Link;

typedef struct {
    char pad00[0x48];
    Link *link;
} Object;

extern Control D_001810A8;
extern float D_001631F8;
extern float D_00143F04;
extern Vec3 D_0016C608;
extern Vec3 D_0016C618;
extern Vec3 D_0016C628;
extern void func_02E6D0(Object *object);
extern void func_0E8AF0(Quat *out, const Vec3 *axis, float angle);
extern void func_0E8648(Quat *out, const Quat *a, const Quat *b);
extern float sqrtf(float x);
extern float atan2f(float y, float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void StepSpring(float *value, float *velocity, float goal, float stiffness, float damping, float limit, int steps)
{
    int i;

    for (i = 0; i < steps; i++) {
        float speed = (goal - *value) * stiffness - *velocity * damping;

        *velocity = speed;
        if (speed > limit) {
            *velocity = limit;
        } else if (speed < -limit) {
            *velocity = -limit;
        }
        *value += *velocity;
    }
}

static __inline__ void UpdateSpring(float *value, float *velocity, float goal, float stiffness, float damping, float limit, float time)
{
    int steps = (int)(time * 59.998802185058594f);
    int most = 2;

    StepSpring(value, velocity, goal, stiffness, damping, limit, *Min(&steps, &most));
}

static __inline__ float Dot4(const Quat *a, const Quat *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}

static __inline__ void Scale3(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void NormalizePose(Pose *pose)
{
    float length = Dot4(&pose->rotation, &pose->rotation);

    if (__builtin_fabsf(length) > 0.0001f) {
        float inverse = 1.0f / Sqrt(length);

        Scale3((Vec3 *)&pose->rotation, inverse);
        pose->rotation.w *= inverse;
    }
}

void func_04E3B8(Object *object)
{
    Actor *actor;
    Pose *pose;
    Quat turn;
    float lean;
    float bank;
    float pitch;

    func_02E6D0(object);
    actor = object->link->actor;
    if (actor == 0 || actor->vehicle == 0) {
        return;
    }
    lean = D_001810A8.stick <= 0.0f ? D_001631F8 : 15.0f;
    bank = -30.0f;
    pitch = 1.5f;
    lean *= D_001810A8.stick;
    bank = D_001810A8.stick * bank;
    if (actor->state != 3) {
        pitch = atan2f(actor->movement.y, sqrtf(actor->movement.x * actor->movement.x + actor->movement.z * actor->movement.z)) * pitch;
        lean *= 0.75f;
        bank *= 0.75f;
    } else {
        pitch = D_001810A8.slope * pitch;
    }
    if (actor->pose.mode != 0x14) {
        bank = lean = pitch = 0.0f;
    }
    UpdateSpring(&D_001810A8.lean.angle, &D_001810A8.lean.velocity, lean, D_001810A8.lean.stiffness, D_001810A8.lean.damping, D_001810A8.lean.limit, D_00143F04);
    UpdateSpring(&D_001810A8.bank.angle, &D_001810A8.bank.velocity, bank, D_001810A8.bank.stiffness, D_001810A8.bank.damping, D_001810A8.bank.limit, D_00143F04);
    UpdateSpring(&D_001810A8.pitch.angle, &D_001810A8.pitch.velocity, pitch, D_001810A8.pitch.stiffness, D_001810A8.pitch.damping, D_001810A8.pitch.limit, D_00143F04);
    pose = &actor->pose;
    func_0E8AF0(&pose->rotation, &D_0016C618, D_001810A8.lean.angle);
    func_0E8AF0(&turn, &D_0016C628, D_001810A8.pitch.angle);
    func_0E8648(&pose->rotation, &pose->rotation, &turn);
    func_0E8AF0(&turn, &D_0016C608, D_001810A8.bank.angle);
    func_0E8648(&pose->rotation, &pose->rotation, &turn);
    NormalizePose(pose);
}
