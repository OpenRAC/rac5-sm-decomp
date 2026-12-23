/* RAC5 role
 * Symbol: func_10B650
 * Name: StartPathGlide
 * Kind: descriptive
 * Subsystem: Camera / Path animation
 * Confidence: medium
 * Behavior: Prepares a timed glide of the object from its stored start point
 *   at 0x1E4 to its end point at 0x1FC. It normalizes the difference (or takes
 *   the forward axis of D_002F3D68 when the points coincide), splits the
 *   distance into a ramp and a cruise phase, stores the reciprocal times and
 *   fade factors, builds the start pose from the direction and binds the
 *   effect preset. It returns nothing.
 * Evidence: func_0E5AD8 splits the distance from the speed and acceleration
 *   of the settings at 0x230, func_10B2B8 builds the basis from the direction
 *   and func_0FCE60 and func_0FD520 set up the ring record with the callback
 *   func_0FD598. The body is only reached through a pointer table; the class
 *   name is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10B650, LEVEL_21.REL + 0x10B650; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10B650 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    char pad_00[0xC];
    float speed_0C;
    float accel_10;
    char pad_14[0xB4];
    char effect_C8[4];
} Config;

typedef struct {
    char pad_00[8];
    float time_08;
    float rate_0C;
    float cruise_10;
    float cruiseInv_14;
    float restInv_18;
    Vec3 delta_1C;
    unsigned char done_28;
    char pad_29[3];
    float fadeBase_2C;
    float fadeRate_30;
    char pad_34[0x80];
    Quat pose_B4;
    Vec3 pos_C4;
    char pad_D0[4];
    char ring_D4[0x110];
    Vec3 start_1E4;
    char pad_1F0[0xC];
    Vec3 end_1FC;
    Quat startPose_208;
    char pad_218[0x18];
    Config *config_230;
    char pad_234[0x74];
    float fade_2A8;
} Object;

extern Basis D_002F3D68;

extern float sqrtf(float x);
extern void func_0E5AD8(float *ramp, float *pa, float *pb, float dist, float lim, float acc);
extern void func_10B2B8(Basis *out, Vec3 *direction);
extern void func_0E8A98(void *dst, void *src);
extern int *func_0FCE60(void *a0, int a1);
extern void func_0FD520(int *entry, char *preset);
extern void func_0FD598(void *out, void *entry, float scale);

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeOr(Vec3 *out, Vec3 *v, Vec3 *other)
{
    float len;
    float inv;

    if (LengthSq(v) < 2.3841858e-07f) {
        out->x = other->x;
        out->y = other->y;
        out->z = other->z;
        return;
    }
    len = sqrtf(LengthSq(v));
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

void func_10B650(Object *o)
{
    Vec3 delta;
    Vec3 dir;
    Basis basis;
    float ramp;
    float total;
    float cruise;
    float rate;
    float fade;
    float inv;
    float base;
    float speed;
    float accel;
    float dist;
    Basis *reference = &D_002F3D68;
    Config *config = o->config_230;

    Sub(&delta, &o->end_1FC, &o->start_1E4);
    NormalizeOr(&dir, &delta, &reference->forward);
    speed = config->speed_0C;
    accel = config->accel_10;
    dist = Length(&delta);
    func_0E5AD8(&ramp, &total, &cruise, dist, speed, accel);
    rate = 1.0f / total;
    fade = ramp * rate;
    inv = 1.0f / (1.0f - fade);
    base = -fade * inv;
    func_10B2B8(&basis, &dir);
    o->time_08 = 0.0f;
    o->rate_0C = rate;
    o->cruise_10 = cruise;
    o->cruiseInv_14 = 1.0f / cruise;
    o->restInv_18 = 1.0f / (2.0f - cruise);
    o->delta_1C = delta;
    o->fadeBase_2C = base;
    o->fadeRate_30 = inv;
    o->done_28 = 0;
    func_0E8A98(&o->pose_B4, &basis);
    o->pos_C4 = o->start_1E4;
    o->startPose_208 = o->pose_B4;
    func_0FD520(func_0FCE60(o->ring_D4, (int)func_0FD598), config->effect_C8);
    o->fade_2A8 = 1.0f;
}
