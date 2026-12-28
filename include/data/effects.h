/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    s32 icon;
    u32 unk_04[2];
    s32 slot_id;
} CrossbowStage;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
} MotionSpawnPreset;

typedef struct {
    s32 rings;
    s32 segments;
    f32 inner;
    f32 outer;
    f32 height;
} MeshRingSettings;

typedef struct {
    f32 period;
    u32 unk_04[2];
    u32 start_color;
    u32 end_color;
    u32 unk_14[4];
} ShieldTrailStyle;

typedef struct {
    u16 repeat;
    u16 height;
    u16 low_color;
    u16 high_color;
    u32 segments;
    s32 slot;
} SproutBand;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    Vec3 vector;
    u32 unk_14[3];
} MenuPreviewEmitter;

typedef struct {
    f32 speed;
    f32 arc_min;
    f32 arc_max;
    f32 step;
    f32 size_min;
    f32 size_max;
    f32 size_ratio;
    f32 life_min;
    f32 life_max;
    f32 spin_max;
    u32 color_from;
    u32 color_to;
    u32 glow_from;
    u32 glow_to;
} ParticleFanSettings;

typedef struct {
    u8 kind;
    u8 unk_01[15];
    s32 id;
} BeamSlotSource;

typedef struct {
    f32 x;
    f32 y;
    s32 unk_08;
    s32 unk_0C;
    f32 segments_per_unit;
    f32 z;
} MenuBeamStyle;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 fade_start;
    f32 size_end;
    f32 size_start;
    u32 color;
    Vec3 drift;
    f32 turn_min;
    f32 turn_max;
    f32 life_range;
    f32 speed_range;
    f32 size_range;
    f32 fade_rate;
    u32 rgb;
    f32 alpha;
    f32 turn_range;
} SpriteEmissionSettings;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    u32 color;
    Vec3 velocity;
    f32 life_scale;
    f32 size_scale;
    f32 unk_34;
    f32 unk_38;
    u32 rgb;
    f32 alpha;
    u32 colors[4];
    s32 color_count;
} CloudEmissionSettings;

typedef struct {
    f32 duration;
    f32 scalar_end;
    f32 scalar_start;
    u32 color_end;
    u32 color_start;
    u32 unk_14;
    f32 elapsed;
    f32 inverse_duration;
    f32 base_scalar;
    f32 scalar_delta;
    f32 base_r;
    f32 delta_r;
    f32 base_g;
    f32 delta_g;
    f32 base_b;
    f32 delta_b;
    f32 delta_a;
    f32 inverse_remaining;
} SparkColorEnvelope;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 fade_divisor;
    s32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u32 unk_20;
} DecoyRingSettings;

typedef struct {
    f32 duration;
    f32 damping;
    f32 upper;
    f32 lower;
    u32 color;
    f32 start;
    f32 end;
    f32 rate;
    f32 difference;
    f32 gain;
    u32 rgb;
    f32 alpha;
    f32 slope;
} ParticleFadeSettings;

typedef struct {
    f32 start_min;
    f32 start_max;
    f32 range_min;
    f32 range_max;
} GradientLimits;

typedef struct {
    f32 first;
    f32 second;
    f32 first_squared;
    f32 scaled_difference;
} SquaredDiscRange;

typedef struct {
    f32 first_min;
    f32 first_max;
    f32 second_min;
    f32 second_max;
    f32 first_step;
    f32 second_step;
} BeamEmissionRanges;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    Vec3 unk_08;
    Vec3 unk_14;
    u32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    Vec3 unk_30;
} EmitterVectors;

typedef struct {
    u8 unk_00[16];
    u8 *active;
    void *instance;
    u8 unk_18[28];
} RecordManagerLink;

typedef struct {
    f32 unk_00;
    f32 fade;
    f32 gravity;
    u8 unk_0C[12];
} PiecePhysics;

typedef struct {
    f32 duration;
    f32 scale;
    f32 size_min;
    f32 size_max;
    u8 unk_10[4];
    s32 spin_x;
    s32 spin_y;
    u8 unk_1C[4];
} DriftSettings;

typedef struct {
    f32 height_offset;
    f32 fade_time;
    f32 gravity;
    f32 bounce;
    f32 friction;
    u8 unk_14[4];
} RockTuning;

typedef struct {
    ParticleRange speed;
    ParticleRange spin;
    ParticleRange duration;
    ResourceNames resources;
} DriftRanges;

typedef struct {
    u8 unk_00[12];
    Vec3 vector;
} EmitterVector;

typedef struct {
    u32 count;
    u8 unk_04[12];
    u32 start_color;
    u32 end_color;
    f32 life_min;
    f32 life_max;
    f32 width;
    f32 height;
    f32 spin;
    f32 size_min;
    f32 size_max;
    u8 unk_34[132];
} SparkBurst;

typedef struct {
    f32 values[4];
    u8 unk_10[40];
} ParticleSettings;

typedef struct {
    GradientLimits limits;
    void *keys;
    s32 count;
    f32 start_step;
    f32 range_step;
} GradientCurve;

typedef struct {
    GradientCurve curve;
    u8 unk_20[4];
} GradientCurveStorage;

typedef struct {
    BeamSlotSource source;
    u8 unk_14[48];
} BeamSourceStorage;

typedef struct {
    BeamSlotSource source;
    u8 unk_14[52];
} BeamSourceBlock;

typedef struct {
    f32 time;
    u32 color;
    f32 value;
    f32 next_time;
    f32 value_slope;
    f32 color_slope[4];
} EffectGradientKey;

typedef struct {
    EffectGradientKey keys[3];
    u8 unk_6C[4];
} ShortGradientKeys;

typedef struct {
    EffectGradientKey keys[5];
    u8 unk_B4[4];
} DefinitionGradientKeys;

typedef struct {
    EffectGradientKey keys[13];
    u8 unk_1D4[4];
} MarkGradientKeys;

typedef struct {
    s32 count;
    f32 start_step;
    f32 range_step;
    u8 unk_0C[4];
} GradientCurveTail;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u8 unk_08[8];
    f32 unk_10[8];
    u32 unk_30;
    u32 unk_34;
} EffectDefinitionRow;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    f32 unk_08[4];
    u32 unk_18;
    f32 unk_1C;
    u8 unk_20[16];
} EffectDefinitionPart;

typedef struct {
    u32 descriptor;
    u8 unk_04[8];
} SpriteDescriptorStorage;

typedef struct {
    f32 offset;
    u8 unk_04[4];
} TextureOffsetStorage;

typedef struct {
    u32 count;
    u8 unk_04[4];
} AppendCountStorage;

typedef struct {
    u32 key;
    u32 packed;
} EffectRecordHeader;

typedef struct {
    f32 speed[2];
    f32 angle[2];
    f32 size[2];
    s32 delay[2];
    s32 time[2];
    f32 cone;
    u32 count;
    u32 color_low;
    u32 color_high;
} FollowerFlameRow;

typedef struct {
    FollowerFlameRow rows[4];
    ResourceNames resources;
} FollowerFlameBlock;

typedef struct {
    f32 values[9];
    u32 color;
    ResourceNames resources;
} BurstSettingsBlock;

typedef struct {
    f32 values[3];
    u32 color;
    f32 unk_10[5];
} EyeSubobjectSettings;

typedef struct {
    u32 flags;
    u8 unk_04[12];
} DrawWordBlock16;

typedef struct {
    u32 flags;
    u8 unk_04[4];
} DrawWordBlock8;

typedef struct {
    u32 color;
    u8 unk_04[8];
} PortalGlowBlock;

typedef struct {
    TextureCoordinates step;
    ResourceNames resources;
} EyeScrollBlock;

typedef struct {
    f32 values[10];
    u32 color;
    u8 unk_2C[132];
} HandSparkBlock;

typedef struct {
    f32 values[10];
    u32 color;
    u8 unk_2C[12];
} TowerEffectBlock;

typedef struct {
    f32 horizontal[4];
    f32 vertical[4];
} DamageSpeedTables;

typedef struct {
    f32 size_min;
    u32 unk_04;
    f32 life_min;
    u32 unk_0C;
    f32 speed_min;
    u32 unk_14;
    u32 color;
    f32 shade_min;
    u32 unk_20;
    f32 size_scale;
    f32 life_scale;
    f32 speed_scale;
    f32 shade_scale;
} DebrisRanges;

typedef struct {
    f32 speed;
    f32 spread;
    f32 gravity;
    f32 lift;
} ArcSettings;
