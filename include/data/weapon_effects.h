/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    f32 low;
    f32 high;
} ParticleRange;

typedef struct {
    f32 unk_00[2];
    s32 unk_08;
} WeaponSample;

typedef struct {
    ParticleRange distance;
    ParticleRange size;
    ParticleRange time;
} DebrisLaunch;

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
    u32 inner;
    u32 middle;
    u32 outer;
} BlitzFlashColors;

typedef struct {
    Vec3 position;
    f32 parameters[9];
} FireEffect;

typedef struct {
    s32 low;
    s32 high;
} ParticleIntRange;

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
    f32 width;
    f32 depth;
    f32 height;
    u8 pad_0C[4];
} TracerCone;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    f32 low;
    f32 high;
    f32 unk_10;
    s32 unk_14[3];
} HeightEffect;

typedef struct {
    s32 kind;
    s32 value;
    f32 radius;
    u32 unk_0C[2];
    u32 count;
    u32 color;
    f32 size;
    f32 size_step;
    f32 offset;
    f32 offset_step;
} BoltSpriteType;

typedef struct {
    BoltSpriteType types[5];
    u32 unk_DC;
} BoltSpriteTypes;

typedef struct {
    s32 count;
    s32 effects[4];
} ProjectilePreset;

typedef struct {
    ProjectilePreset presets[7];
    u32 unk_8C;
} ProjectilePresets;

typedef struct {
    ParticleRange size;
    ParticleRange turn;
    ParticleIntRange life;
    ParticleIntRange duration;
    u32 count;
    u32 colors[2];
} FireFadeEmitter;

typedef struct {
    FireFadeEmitter emitters[3];
    u32 unk_84;
} FireFadeTable;

typedef struct {
    ParticleRange radius;
    ParticleRange size;
    ParticleRange growth;
    ParticleRange spin;
    s32 life_min;
} ConeTuningStart;

typedef struct {
    s32 life_max;
    ParticleRange fade;
    f32 cone;
    u32 count;
} ConeTuningEnd;

typedef struct {
    ConeTuningStart start;
    ConeTuningEnd end;
} ConeTuning;

typedef struct {
    u32 halo;
    u32 inner;
    f32 size;
    u32 unk_0C[6];
    s32 unk_24;
    u32 unk_28[8];
} WeaponHaloRow;

typedef struct {
    Vec3 offset;
    u32 unk_0C[3];
} MuzzleDefault;

typedef struct {
    f32 duration;
    u32 unk_04[9];
} AttachedSlotSettings;

typedef struct {
    f32 values[10];
    u32 unk_28[4];
} EffectSetupData;

typedef struct {
    u32 keys[3];
    u32 unk_0C;
} AcidSoundKeys;

typedef struct {
    s32 lists[10];
    ResourceNames resources;
} AcidLists;

typedef struct {
    s32 rows[10];
    ResourceNames resources;
} SplashRows;

typedef struct {
    s32 keys[3];
    u32 unk_0C;
    ResourceNames resources;
} DebrisKeys;

typedef struct {
    f32 steps[4];
    ResourceNames resources;
} SpinSteps;

typedef struct {
    WeaponSample sample;
    u32 unk_0C;
    ResourceNames resources;
} GloveSample;

typedef struct {
    s32 rows[8];
    ResourceNames resources;
} HitRows;

typedef struct {
    Vec4 point;
    ResourceNames resources;
} LocalVector;

typedef struct {
    f32 upper[2];
    u32 unk_08[2];
    ResourceNames resources;
} PhaseLimits;

typedef struct {
    Vec3 offsets[3];
    u32 unk_24;
    ResourceNames resources;
} DebrisOffsets;

typedef struct {
    Vec3 vector;
    u32 unk_0C;
    ResourceNames resources;
} EffectVector;

typedef struct {
    WeaponHaloRow rows[8];
    ResourceNames resources;
} WeaponHalos;

typedef struct {
    u32 lifetimes[2];
    ResourceNames resources;
} TraceTimes;

typedef struct {
    u32 unk_00[4];
    void *link_10;
    u32 unk_14;
    void *links[3];
    u32 unk_24[5];
    ResourceNames resources;
} BoltLinks;

typedef struct {
    PaddedSpring spring;
    ResourceNames resources;
} SpringNames;

typedef struct {
    DebrisLaunch ranges;
    ResourceNames resources;
} DebrisThrowNames;

typedef struct {
    u32 unk_00;
    f32 values[4];
    u32 unk_14[9];
    ResourceNames resources;
} HeightParticle;

typedef struct {
    f32 unk_00;
    u32 unk_04;
    ResourceNames resources;
} CrateDefaults;

typedef struct {
    Matrix matrix;
    ResourceNames resources;
} BurstMatrix;

typedef struct {
    Vec4 point;
    u32 unk_10[2];
    ResourceNames resources;
} DropPoint;

typedef struct {
    f32 values[8];
    u32 unk_20[4];
    ResourceNames resources;
} StreakData;

typedef struct {
    ConeTuning emitters[3];
    ResourceNames resources;
} FireCones;

typedef struct {
    u32 unk_00[4];
    void *link_10;
    u32 unk_14[2];
    void *link_1C;
    u32 unk_20[2];
    ResourceNames resources;
} CarLinks;
