/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u32 colors[10];
} AcidDropColors;

typedef struct {
    u32 inner;
    u32 middle;
    u32 outer;
} BlitzFlashColors;

typedef struct {
    s32 options[3];
} BlitzFlashOptions;

typedef struct {
    f32 x;
    f32 z;
} ThrowQuadrant;

typedef struct {
    Vec3 position;
    f32 parameters[9];
} FireEffect;

typedef struct {
    f32 low;
    f32 high;
} ParticleRange;

typedef struct {
    s32 low;
    s32 high;
} ParticleIntRange;

typedef struct {
    ParticleRange distance;
    ParticleRange size;
    ParticleRange time;
} DebrisLaunch;

typedef struct {
    f32 unk_00;
    f32 fade;
    f32 gravity;
    f32 unk_0C[3];
} DebrisMotion;

typedef struct {
    ParticleRange speed;
    ParticleRange angle;
    ParticleRange size;
    ParticleIntRange delay;
    ParticleIntRange time;
    f32 cone;
    u32 count;
    u32 color_low;
    u32 color_high;
} EffectSlotConfig;

typedef struct {
    f32 speed;
    f32 spread;
    f32 gravity;
    f32 lift;
} ArcParticleSettings;

typedef struct {
    f32 width;
    f32 cosine;
    f32 radius;
    f32 strict_cosine;
    f32 back;
    u32 unk_14[2];
    u8 always;
    u8 lower_first;
    u8 check_sight;
    u8 check_near;
    u8 round;
    u8 pad_21[3];
} BlasterAim;

typedef struct {
    f32 width;
    f32 depth;
    f32 height;
    u8 pad_0C[4];
} TracerCone;

typedef struct {
    f32 unk_00[2];
    s32 unk_08;
} WeaponSample;
