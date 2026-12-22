/* RAC5 role
 * Symbol: func_0FEB88
 * Name: FireMuzzleAtTarget
 * Kind: descriptive
 * Subsystem: Giant Clank / Mounted guns
 * Confidence: medium
 * Behavior: Computes the world position of one muzzle and the offset to the
 *   target. For a turning mount it changes the offset into the mount space,
 *   splits it into yaw and pitch, limits the yaw to the range of the gun
 *   record and turns the result back into a world direction; for the other
 *   mounts it uses the fixed aim axis. It then calls func_0FDEA0 with the
 *   muzzle position and direction, unless the target lies too far from that
 *   direction.
 * Evidence: func_0EC3A0 multiplies and func_0EB260 inverts matrices,
 *   func_0EABF0 and func_0EA938 transform a point and a vector. func_0FDEA0
 *   receives a kind, a position and a direction in its accepted callers as
 *   well. The gun record holds the mount type, muzzle offsets, the cosine
 *   limit at +0x80 and the yaw limits at +0x90.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FEB88, LEVEL_21.REL + 0x0FEB88; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FEB88 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[9];
} Mat3;

typedef struct {
    int mount_00;
    char pad_04[0x2C];
    Vec3 muzzles_30[6];
    char pad_78[8];
    float limit_80;
    char pad_84[0xC];
    float yaw_low_90;
    float yaw_high_94;
} Gun;

typedef struct {
    char pad_00[0x1E0];
    Vec3 row_1E0;
    Vec3 aim_1EC;
} Actor;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float cosf(float x);
extern float asinf(float x);
extern float atan2f(float y, float x);
extern void func_0EABF0(Vec3 *out, float *matrix, Vec3 *point);
extern void func_0EC3A0(Mat3 *out, float *a, float *b);
extern void func_0EB260(Mat3 *out, Mat3 *m, float *determinant);
extern void func_0EA938(Vec3 *out, float *matrix, Vec3 *v);
extern void func_0FDEA0(int kind, Vec3 *pos, Vec3 *dir);

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ unsigned char NormalizeTo(Vec3 *out, Vec3 *in)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float inverse;

    if (square < 2.3841858e-07f)
        return 0;
    inverse = 1.0f / sqrtf(square);
    out->x = inverse * in->x;
    out->y = inverse * in->y;
    out->z = inverse * in->z;
    return 1;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse = 1.0f / sqrtf(square);

    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
}

static __inline__ float Clamp(float value, float low, float high)
{
    float twice = value + low + fabsf(low - value);

    return (twice + (high + high) - fabsf(high + high - twice)) * 0.25f;
}

static __inline__ float SinFromCos(float angle, float c)
{
    float square = 1.0f - c * c;
    float s = sqrtf(square);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static __inline__ void FromAngles(Vec3 *out, float yaw, float pitch)
{
    float cy = cosf(yaw);
    float sy = SinFromCos(yaw, cy);
    float cp = cosf(pitch);
    float sp = SinFromCos(pitch, cp);

    out->x = cp * cy;
    out->y = cp * sy;
    out->z = -sp;
}

typedef union {
    struct {
        Mat3 world;
        int pad_24[3];
        Mat3 inverse;
        int pad_54[3];
        Vec3 local;
        int pad_6C;
        Vec3 unit;
        int pad_7C;
        Vec3 limited;
    } turn;
    Vec3 unit;
} Work;

void func_0FEB88(int unused, Gun *gun, Actor *actor, int *kind, float *matrix, int muzzle, Vec3 *target)
{
    Vec3 pos;
    Vec3 delta;
    Vec3 dir;
    Work work;
    float yaw;
    float pitch;
    float tilt;

    func_0EABF0(&pos, &actor->row_1E0.x, &gun->muzzles_30[muzzle]);
    func_0EABF0(&pos, matrix, &pos);
    Subtract(&delta, target, &pos);
    switch (gun->mount_00) {
    case 1:
        func_0EC3A0(&work.turn.world, &actor->row_1E0.x, matrix);
        func_0EB260(&work.turn.inverse, &work.turn.world, 0);
        func_0EA938(&work.turn.local, work.turn.inverse.m, &delta);
        if (!NormalizeTo(&work.turn.unit, &work.turn.local))
            return;
        tilt = work.turn.unit.z;
        yaw = atan2f(work.turn.unit.y, work.turn.unit.x);
        pitch = -asinf(tilt);
        yaw = Clamp(yaw, gun->yaw_low_90, gun->yaw_high_94);
        FromAngles(&work.turn.limited, yaw, pitch);
        func_0EA938(&dir, work.turn.world.m, &work.turn.limited);
        Normalize(&dir);
        break;
    case 0:
    case 2:
        func_0EA938(&dir, matrix, &actor->aim_1EC);
        Normalize(&dir);
        break;
    }
    if (NormalizeTo(&work.unit, &delta) && Dot(&work.unit, &dir) < gun->limit_80)
        return;
    func_0FDEA0(*kind, &pos, &dir);
}
