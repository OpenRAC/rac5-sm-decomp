/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    s32 handle[2];
} SoundBankPair;

typedef struct {
    u8 unk_00[40];
    s32 unk_28;
} TrailParticleStyle;

typedef struct {
    f32 size_min;
    f32 size_max;
    u8 unk_08[28];
    u32 color;
} ShotSparkStyle;

typedef struct {
    u8 unk_00[44];
} BlitzPuffStyle;

typedef struct {
    f32 right_scale;
    u8 unk_04[32];
} ShimmerSettings;

typedef struct {
    f32 multiplier[4];
    u8 unk_10[4];
} IndexedMultipliers;

typedef struct {
    f32 radius_scale;
    u8 unk_04[12];
} BlitzNearSettings;
