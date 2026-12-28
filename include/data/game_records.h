/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    f32 width;
    f32 height;
} MpMarkerSize;

typedef struct {
    u8 unk_00[4];
    f32 projectile_damage;
    f32 blossom_damage;
    u8 unk_0C[20];
} MpClassTuning;

typedef struct {
    f32 unk_00;
    f32 fade_life;
    f32 gravity;
    f32 friction;
    f32 restitution;
    void *sound;
} MpDebrisMotion;

typedef struct {
    f32 speed_low;
    f32 speed_high;
    f32 life_low;
    f32 life_high;
    f32 time_low;
    f32 time_high;
} MpDebrisLaunch;

typedef struct {
    u8 kind[5];
    u8 heading[5];
    u8 unk_0A[14];
    u8 view_bit;
    u8 unk_19[3];
} MpPieceLayout;

typedef struct {
    u8 animations[3];
    u8 blend;
} MpRamSteps;

typedef struct {
    f32 width;
    u32 color;
    f32 density;
    f32 unk_0C;
    f32 unk_10;
} MpDroneBeam;

typedef struct {
    f32 unk_00[2];
    s32 flag;
} MiniTurretDefaults;

typedef struct {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    s32 payload[3];
} McpMessagePacket;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    char *name;
    u32 signature;
    s32 unk_10;
    s32 unk_14;
} HeroSkinEntry;

typedef struct {
    u8 unk_00[16];
    char *name;
    char *names[3];
    u32 signature;
    u32 signatures[3];
    s32 unk_30;
    s32 unk_34[3];
} HeroSkinGroup;

typedef struct {
    u32 bone;
    s32 unk_04;
    Matrix matrix;
} McpExhaustEmitter;

typedef struct {
    s32 unk_00;
    s32 resource;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} MpBeamSetup;

typedef struct {
    u8 unk_00[4];
    f32 width;
    u8 unk_08[80];
} MpBeamConfig;

typedef struct {
    u8 unk_00[4];
    u16 unk_04;
    u16 unk_06;
    u8 unk_08[8];
} MpUfoDrawBlock;

typedef struct {
    u8 unk_00[16];
    f32 frames;
    u8 unk_14[52];
} RaceBoostTuning;

typedef struct {
    f32 scale[6];
    ResourceNames resources;
} RaceSparkWidths;

typedef struct {
    Vec3 offsets[3];
    u8 unk_24[4];
} MpTripleOffsets;

typedef struct {
    s32 keys[6];
    u8 unk_18[4];
} MpWaterKeys;

typedef struct {
    s32 handles[4];
    u8 unk_10[4];
} MpBeamHandles;

typedef struct {
    MpBeamSetup settings[4];
    ResourceNames resources;
} MpBeamResources;

typedef struct {
    f32 values[4];
    u8 unk_10[128];
} MpImpulseScales;

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
    u8 unk_0C[132];
} MpFacingSpring;

typedef struct {
    HeroSkinGroup groups[13];
    u8 unk_340[12];
} McpHeroSkinTable;

typedef struct {
    void **buffers;
} RaceBufferList;

typedef struct {
    void **buffers;
    u8 unk_04[12];
} RaceSurfaceBuffers;

typedef struct {
    void **buffers;
    u8 unk_04[4];
} RaceSentryBuffers;

typedef struct {
    Vec4 position;
    u8 unk_10[8];
} McpCameraPosition;

typedef struct {
    f32 value;
    u8 unk_04[4];
} MpTurretSoundValue;

typedef struct {
    MpDebrisLaunch launch;
    ResourceNames resources;
} MpDebrisSettings;

typedef struct {
    f32 angle[2];
    u8 unk_08[128];
} MpHitAngles;

typedef struct {
    f32 right;
    f32 forward;
    ResourceNames resources;
} MpBarrelShift;

typedef struct {
    f32 size[2];
    ResourceNames resources;
} MpThrusterSizes;

typedef struct {
    f32 speed[2];
    ResourceNames resources;
} MpDamageSpeeds;

typedef struct {
    FallTuning tuning;
    u8 unk_14[132];
} MpFallBlock;

typedef struct {
    FallTuning tuning;
    u8 unk_14[12];
} MpDropBlock;

typedef struct {
    MpRamSteps steps;
    u8 unk_04[132];
} MpRamBlock;

typedef struct {
    TextureCoordinates uv;
    ResourceNames resources;
} RaceTexBlock;

typedef struct {
    WeaponSample sample;
    u8 unk_0C[124];
} TreehouseSecondSample;
