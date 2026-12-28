/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} ArenaEntry;

typedef struct {
    Vec3 position;
    f32 minimum;
    f32 maximum;
    f32 range;
} GrowthPadEmitter;

typedef struct {
    u8 unk_00[4];
    f32 first_duration;
    f32 second_duration;
    u8 unk_0C[4];
    f32 unk_10;
    u8 unk_14[12];
} PairedParticleSettings;

typedef struct {
    f32 x;
    f32 y;
} TossScale;

typedef struct {
    s32 first;
    s32 second;
} TriggerKeyPair;

typedef struct {
    f32 time;
    Vec3 offset;
    f32 radius;
    f32 strength;
    f32 amount;
    s32 sparks;
} SmasherAttack;

typedef struct {
    f32 positive_scale;
    f32 negative_scale;
    f32 threshold;
    f32 blend;
    u8 positive_animation;
    u8 negative_animation;
    u8 idle_animation;
    u8 pad_13[1];
} GadgetAnimation;

typedef struct {
    f32 values[11];
} RamTuning;

typedef struct {
    u8 unk_00[8];
    u16 extend;
    u16 retract;
} RamAnimation;

typedef struct {
    s32 first;
    f32 y;
    s32 second;
    u8 unk_0C[4];
} FlameShot;

typedef struct {
    ArenaEntry groups[3][5];
} ArenaGroupRow;

typedef struct {
    u16 extend;
    u16 retract;
    u8 unk_04[124];
} SawAnimationSettings;

typedef struct {
    u8 unk_00[44];
    u32 count;
    u8 unk_30[8];
} ExhaustFlareSettings;

typedef struct {
    u8 unk_00[28];
    u32 segments;
    f32 offset;
    u8 unk_24[8];
    f32 texture_scale;
    u8 unk_30[4];
    f32 release_duration;
    u8 unk_38[16];
} SurvivalBeamSettings;

typedef struct {
    u8 unk_00[12];
    Vec3 vector;
} ModeEffectPreset;

typedef struct {
    f32 positive_scale;
    f32 negative_scale;
    f32 threshold;
} AnimationInput;

typedef struct {
    f32 blend;
    u8 positive_animation;
    u8 negative_animation;
    u8 idle_animation;
    u8 pad_07[1];
    u8 unk_08[4];
} AnimationSelection;

typedef struct {
    f32 right;
    f32 forward;
} VehicleBoxExtents;

typedef struct {
    f32 immediate_limit;
    f32 nearer_chance;
    f32 distant_chance;
    f32 distance_squared;
} QueryThresholds;

typedef struct {
    u32 color;
    f32 width;
    f32 length;
    f32 width_factor;
    u8 unk_10[4];
    u32 count;
    f32 size;
    u8 unk_1C[4];
} StreakSettings;

typedef struct {
    u8 unk_00[20];
    u8 enabled;
    u8 unk_15[3];
} LinkedEmitterSettings;
