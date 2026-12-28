/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    s32 signature;
    f32 ratios[4];
} KalidonSoundPreset;

typedef struct {
    u8 unk_00[16];
    u32 color;
    u32 fade;
    f32 speed_low;
    f32 speed_high;
    f32 length;
    f32 width;
    f32 thin;
    f32 life_low;
    f32 life_high;
    u8 unk_34[6];
    u8 group;
    u8 pad_3B[1];
} PlatformTrail;

typedef struct {
    u8 start;
    u8 walk;
    u8 turn;
    u8 run;
} WalkerAnimations;

typedef struct {
    MotionSpring spring;
    u8 unk_0C[12];
    f32 speed;
    u8 unk_1C[20];
} KalidonWalkerTuning;

typedef struct {
    u32 count;
    u8 unk_04[12];
    u32 color;
    u32 end_color;
    f32 speed_min;
    f32 speed_max;
    f32 length;
    f32 width;
    f32 shrink;
    f32 life;
    u8 unk_30[4];
    f32 scale;
    u8 mode;
    u8 style;
    u8 unk_3A[6];
} MungoBurst;

typedef struct {
    u8 unk_00[4];
    f32 fade;
    f32 gravity;
    u8 unk_0C[12];
} PieceMotion;

typedef struct {
    DebrisLaunch launch;
    u8 unk_18[4];
} ProbeLaunchSettings;

typedef struct {
    s32 index;
    u8 unk_04[8];
} ParticleHeadingCursor;

typedef struct {
    f32 size_low;
    f32 size_high;
    f32 life_low;
    f32 life_high;
    f32 speed_low;
    f32 speed_high;
    f32 brightness_low;
    f32 brightness_high;
    f32 gravity;
    u8 unk_24[4];
    u32 color;
    u8 unk_2C[4];
} WeaponConeStyleBlock;

typedef struct {
    u32 color;
    f32 width;
    f32 swing;
    u8 unk_0C[8];
    s32 segments;
    u8 unk_18[8];
    s32 state;
    u8 unk_24[4];
    f32 spacing;
    u8 unk_2C[8];
    u32 index;
    u32 flags;
    u8 settings[32];
    s32 emitter;
    f32 turn_sine;
    f32 turn_cosine;
    f32 curl_sine;
    f32 curl_cosine;
    u8 unk_70[16];
} GateParticleBand;

typedef struct {
    u32 color;
    s32 count;
    u8 unk_08[4];
    f32 scale[2];
    u8 unk_14[12];
    s32 state;
    f32 sine;
    f32 cosine;
    u8 unk_2C[8];
} GateSpriteRing;

typedef struct {
    u8 unk_00[20];
    u8 on;
    u8 unk_15[7];
} ControllerLinkSettings;

typedef struct {
    u32 key;
    u8 unk_04[92];
} WorkerModelKeyBlock;

typedef struct {
    u8 settings[44];
    u8 unk_2C[4];
    ResourceNames resources;
} MagneticRoomBurstBlock;

typedef struct {
    u8 pad_00[14];
    char resource_names[120];
    char runtime_text[12];
    u8 unk_92[4];
} SpatialSoundStrings;

typedef struct {
    Vec3 offsets[2];
    f32 unk_18[3];
    u8 unk_24[12];
    ResourceNames resources;
} PlantParticleOffsets;

typedef struct {
    s32 indices[3];
    u8 unk_0C[12];
    ResourceNames resources;
} PlatformSupportIndices;

typedef struct {
    DebrisLaunch launch;
    u8 unk_18[8];
    ResourceNames resources;
} DroneEffectSettings;

typedef struct {
    HorizontalOffset offsets[48];
    ResourceNames resources;
} ShockwaveOffsets;

typedef struct {
    f32 values[4];
    u32 unk_10[4];
    ResourceNames resources;
} BombTrackSettings;

typedef struct {
    Vec4 anchors[4];
    ResourceNames resources;
} BoardEffectAnchors;
