/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    s32 kind;
    s32 record;
} ElevatorKindIndex;

typedef struct {
    s32 key;
    f32 value;
} ObjectKeyValue;

typedef struct {
    s32 word[4];
} WaveUploadTag;

typedef struct {
    u8 value;
    u8 unk_01[3];
} StageReset;

typedef struct {
    f32 unk_00[12];
} DebrisPiece;

typedef struct {
    f32 x;
    f32 y;
} WallDirection;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} WallRotation;

typedef struct {
    u8 unk_00[64];
    u32 unk_40;
    u8 unk_44[12];
} GuardSpriteConfig;

typedef struct {
    u8 unk_00[16];
    u32 unk_10;
    u8 unk_14[48];
} MagneticBeamConfig;

typedef struct {
    Vec4 point;
    u8 unk_10[128];
} LunaCameraData;

typedef struct {
    u8 unk_00[44];
    u32 count;
    u8 unk_30[128];
} TwinExhaustData;

typedef struct {
    ElevatorKindIndex indices[5];
    u8 unk_28[120];
} ElevatorData;

typedef struct {
    u32 color;
    f32 fade_time;
    f32 hold_time;
    u8 unk_0C[20];
} TeleporterBeamData;

typedef struct {
    Vec3 points[6];
    u8 unk_48[120];
} RandomSpriteData;

typedef struct {
    s32 unk_00;
    f32 visible_time;
    f32 hidden_time;
    u8 unk_0C[48];
} BoulderSettings;

typedef struct {
    f32 u;
    f32 v;
    u8 unk_08[120];
} StackGlowData;

typedef struct {
    u32 key;
    u32 sound_key;
    void *sound;
} DoorSoundEntry;

typedef struct {
    DoorSoundEntry entries[5];
    u8 unk_3C[12];
} KalidonDoorData;

typedef struct {
    Vec3 position[4];
    u8 unk_30[120];
} DoorPositions;

typedef struct {
    Vec3 full[2];
    u8 unk_18[120];
} SproutScales;

typedef struct {
    Vec3 position;
    u8 unk_0C[124];
} PositionBlock;

typedef struct {
    Vec3 target;
    u8 unk_0C[132];
} MapCutscenePoint;

typedef struct {
    TurnSpring spring;
    u8 unk_0C[124];
} PlatformSpring;

typedef struct {
    TurnSpring spring;
    u8 unk_0C[132];
} DoorSpring;

typedef struct {
    ThrowRanges launch;
    u8 unk_18[120];
} LaunchBlock;

typedef struct {
    Vec4 point;
    u8 unk_10[120];
} HeartRepulsion;

typedef struct {
    f32 size[4];
    u8 unk_10[120];
} HeartLightSizes;

typedef struct {
    FarmerPath movement;
    u8 unk_30[128];
} FarmerWaypoints;

typedef struct {
    f32 rate;
    u8 unk_04[40];
} BladeSettings;

typedef struct {
    u8 unk_00[4];
    f32 first_duration;
    f32 second_duration;
    u8 unk_0C[4];
    f32 unk_10;
    u8 unk_14[12];
} CrateEffectSettings;

typedef struct {
    void *address;
} DataAddress;

typedef struct {
    u32 part_key;
    u32 sound_key;
    void *sound;
} QuodronaDoorKind;

typedef struct {
    s32 key;
    void *setup;
    u8 alpha;
    u8 pad_09[3];
} QuodronaSpawnTemplate;

typedef struct {
    f32 pose;
    s32 value;
    f32 rate;
} PoseRateStep;

typedef struct {
    Vec3 center;
    f32 radius;
} RiderSphere;

typedef struct {
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    f32 scale;
    s32 tag;
} QuodronaBurst;

typedef struct {
    f32 x;
    f32 y;
} TilePair;

typedef struct {
    u8 id;
    u8 pad_01[3];
    f32 weight;
} QuodronaChoice;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} ViewBasis;

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
} ViewSpring;

typedef struct {
    f32 stiffness;
    f32 damping;
    f32 limit;
    f32 turn[3];
    f32 speed;
} CloneSteering;

typedef struct {
    u8 animation;
    u8 unk_01;
    u8 unk_02;
    u8 blend;
} PathActorDeath;

typedef struct {
    u32 index;
    u32 flags;
    f32 width;
    f32 width_range;
    u8 points[4];
    u8 unk_14[396];
} FlyerTrailStyle;

typedef struct {
    u32 index;
    u32 flags;
    f32 width;
    f32 width_range;
    u8 points[4];
    u8 unk_14[404];
} TurretTrailStyle;

typedef struct {
    u32 index;
    u32 flags;
    f32 width;
    f32 width_scale;
    u8 texture[4];
    u8 unk_14[404];
} ShotTrailStyle;

typedef struct {
    s32 key;
    u32 flags;
} BurstKey;

typedef struct {
    u32 signature;
    f32 base_volume;
    f32 pitch;
    f32 inner_range;
    f32 outer_range;
    u8 unk_14;
    u8 pad_15[3];
    f32 unk_18;
    u32 unk_1C[2];
    s32 voice_limit;
    f32 volume;
} GiantClankSound;

typedef struct {
    f32 yaw;
    f32 pitch;
} ExhaustAngles;

typedef struct {
    s32 index;
    Vec3 center;
    Vec3 extent;
} GiantScaleSlot;

typedef struct {
    void *states;
    s32 count;
} GiantStateList;

typedef struct {
    s32 unk_00;
    void *dimensions;
    u8 unk_08[32];
    void *unk_28;
    void *unk_2C;
    u8 unk_30[104];
    s32 random_value;
} GiantLaunchPreset;

typedef struct {
    f32 time;
    u32 bone;
    Vec3 offset;
} GunEvent;

typedef struct {
    u32 bone;
    f32 x;
    f32 y;
    Vec3 offset;
} GunMount;

typedef struct {
    void *item;
    s32 unk_04;
    u32 unk_08[2];
    s32 values[11];
    s32 selection;
    u32 unk_40[5];
} MultiplayerWeaponCell;

typedef struct {
    MultiplayerWeaponCell cells[5];
} MultiplayerWeaponRow;

typedef struct {
    f32 low;
    f32 minimum;
    u8 unk_08[20];
    s32 unk_1C;
    f32 limit;
    u32 unk_24;
    f32 first_cue_frame;
    f32 second_cue_frame;
    u8 unk_30[12];
    f32 walk_limit;
} PlayerMoveSettings;

typedef struct {
    f32 low;
    f32 high;
    s32 id;
    f32 start_frame;
    f32 end_frame;
    u32 unk_14;
    s32 side;
} GroundMoveRange;

typedef struct {
    s32 bone;
    Vec3 start;
    Vec3 end;
} ParticleBoneLine;

typedef struct {
    void **items;
    u32 unk_04;
    s32 current;
    u8 unk_0C[16];
    s32 result;
} MenuInputContext;

typedef struct {
    u32 unk_00[2];
    s16 delta;
    s16 index;
    void *init;
    u32 unk_10[12];
} QuodronaVirtualTable;

typedef struct {
    u32 unk_00[2];
    s16 delta;
    s16 unk_0A;
    void *init;
    u32 unk_10[14];
} ShipVirtualTable;

typedef struct {
    RiderSphere spheres[5];
    u8 unk_50[120];
} RiderCollisionData;

typedef struct {
    Vec3 points[3];
    u32 unk_24;
} RiderProbePoints;

typedef struct {
    s32 pose_id;
    u8 unk_04[8];
    f32 duration_factor_a;
    f32 duration_factor_b;
} RiderProfileRow;

typedef struct {
    RiderProfileRow rows[3];
    u32 unk_3C;
} RiderProfiles;

typedef struct {
    s32 index;
    f32 unk_04;
    u8 unk_08[16];
} RiderCursor;

typedef struct {
    Vec3 position;
    u32 unk_0C;
} LevelPoint;

typedef struct {
    f32 limits[3];
    f32 tuning[3];
    u8 unk_18[24];
} OttoSteering;

typedef struct {
    f32 limit;
    f32 factor;
} QuodronaRewardStep;

typedef struct {
    QuodronaRewardStep steps[4];
    u8 unk_20[128];
} QuodronaRewardData;

typedef struct {
    s32 particle;
    f32 params[6];
} GunBurstStart;

typedef struct {
    s32 unk_00;
    u32 light;
    f32 light_size;
} GunShellStart;

typedef struct {
    s32 unk_00;
    u32 light;
} GunBeamStart;

typedef struct {
    s32 unk_00;
    s32 spark;
} GunSetupStart;

typedef struct {
    u32 key;
    void *init;
    void *index;
} GiantClankHandler;

typedef struct {
    GiantClankHandler handlers[5];
    u32 unk_3C;
} GiantClankSlotData;

typedef struct {
    f32 progress_step;
    f32 angle_step;
    void *on_hit;
    u8 unk_0C[124];
} QuodronaAttackData;

typedef struct {
    u8 unk_00[24];
    f32 duration;
    u8 unk_1C[124];
} QuodronaEffectData;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    f32 density;
    f32 unk_14;
    f32 unk_18;
    u8 unk_1C[124];
} QuodronaTrailData;

typedef struct {
    Vec3 spring;
    u8 unk_0C[132];
} QuodronaTrainingData;

typedef struct {
    Vec4 point;
    u8 unk_10[120];
} QuodronaBasisEnd;

typedef struct {
    Vec3 scale;
    u8 unk_0C[132];
} FloorTileSizeData;

typedef struct {
    s32 sounds[12];
    u8 unk_30[128];
} GiantClankGunIndices;

typedef struct {
    u32 unk_00[15];
    u32 color;
    u8 unk_40[120];
} GiantClankParticleData;

typedef struct {
    s32 words[5];
    u8 unk_14[124];
} GiantShipDefaults;

typedef struct {
    s32 index;
    u8 row[12];
    s32 handle;
    u8 unk_14[12];
} GiantClankKeyPair;

typedef struct {
    GiantClankKeyPair entries[2];
    u8 unk_40[16];
} GiantClankKeyData;

typedef struct {
    f32 lifetime;
    f32 unk_04;
    f32 speed_min;
    f32 speed_max;
    f32 cone;
    f32 spin_min;
    f32 spin_max;
    u8 unk_1C[12];
} GiantDebrisSettings;

typedef struct {
    u32 unk_00[4];
    void *sweep;
    u32 unk_14[5];
} ShipSweepCallbacks;

typedef struct {
    u32 unk_00[4];
    void *sweep;
    u8 unk_14[260];
} ShipMeshCallbacks;
