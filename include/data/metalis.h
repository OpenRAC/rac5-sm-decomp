/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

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

typedef struct {
    u8 unk_00[20];
    u32 count;
    void *records;
    void *tail;
} DamageEffectSet;

typedef struct {
    s32 unk_00;
    u8 unk_04[8];
    void *trail;
    u32 inner_color;
    u32 outer_color;
} BeamVariant;

typedef struct {
    AnimationInput input;
    AnimationSelection selection;
} AnimationSettings;

typedef struct {
    s32 kind;
    s32 value;
    s32 item;
    u32 unk_0C;
    s32 flag;
} ArenaAwardEntry;

typedef struct {
    ArenaAwardEntry prizes[3];
    u32 unk_3C;
} ArenaPrizeTable;

typedef struct {
    s32 entries[4][3];
} ArenaLookupRow;

typedef struct {
    ArenaLookupRow row;
    u32 unk_30[2];
    ResourceNames resources;
} ArenaLookupEnd;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    f32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} SurvivalLinkedSettings;

typedef struct {
    SurvivalLinkedSettings settings;
    u32 unk_14;
} SurvivalLinkedStorage;

typedef struct {
    u32 count;
    u8 unk_04[24];
} FlyingCarCountStorage;

typedef struct {
    u8 initialized;
    u8 unk_01[7];
} SmasherInitFlag;

typedef struct {
    f32 x0;
    f32 x1;
    s32 unk_08;
    s32 unk_0C;
    f32 y0;
    f32 y1;
    f32 width;
    s32 unk_1C;
    s32 unk_20;
    u32 unk_24;
} DerbyEmissionBox;

typedef struct {
    f32 values[4];
    u32 unk_10[4];
} MetalisTrackSetup;

typedef struct {
    BlasterAim aim;
    u32 unk_24;
    ResourceNames resources;
} FlingerQuerySettings;

typedef struct {
    f32 values[32];
    ResourceNames resources;
} DerbyCrateDefaults;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 spin;
    s32 unk_0C;
    f32 unk_10[4];
    ResourceNames resources;
} DerbySecondaryEffect;

typedef struct {
    LinkedEmitterSettings settings;
    ResourceNames resources;
} DerbyTeleportEffect;

typedef struct {
    LinkedEmitterSettings settings;
    char resource_names[120];
    char runtime_text[16];
} DerbyTeleportEffectExtended;

typedef struct {
    s32 keys[6];
    u8 unk_18[8];
    ResourceNames resources;
} DerbySoundKeys;

typedef struct {
    f32 settings[11];
    u8 unk_2C[12];
    ResourceNames resources;
} FlingerApproach;

typedef struct {
    Vec3 offset;
    u8 unk_0C[12];
    ResourceNames resources;
} CrusherPointOffset;

typedef struct {
    f32 settings[4];
    char resource_names[120];
    char runtime_text[16];
} DoorRegistration;

typedef struct {
    void *callbacks[4];
    f32 unk_10[2];
} MetalisContactTable;

typedef struct {
    void *callbacks[4];
    f32 unk_10;
    void *callback_14;
    f32 unk_18[2];
} MicrobotContactTable;

typedef struct {
    s32 indices[4];
    u8 unk_10[8];
    ResourceNames resources;
} SurvivalColorIndices;

typedef struct {
    s32 colors[4];
    ResourceNames resources;
} TossColors;

typedef struct {
    f32 values[9];
    u32 unk_24;
    ResourceNames resources;
} SawContactDust;

typedef struct {
    u32 key;
    s32 unk_04;
    s32 unk_08;
    f32 unk_0C;
} SmasherEffectItem;

typedef struct {
    SmasherEffectItem items[4];
    u8 unk_40[8];
    ResourceNames resources;
} SmasherDamageTail;

typedef struct {
    u32 keys[8];
    ResourceNames resources;
} SurvivalBotSoundKeys;

typedef struct {
    u32 unk_00;
    f32 values[4];
    u32 unk_14;
    f32 unk_18[2];
    ResourceNames resources;
} SurvivalSpawnerEffect;

typedef struct {
    HorizontalOffset normal;
    HorizontalOffset corner;
} DerbyBoundarySide;

typedef struct {
    DerbyBoundarySide sides[4];
    ResourceNames resources;
} DerbyBoundarySides;

typedef struct {
    s32 key;
    u32 unk_04;
    ResourceNames resources;
} MissileSoundKey;

typedef struct {
    f32 max_speed;
    f32 max_reverse;
    f32 turn;
    f32 acceleration;
    f32 reverse;
    f32 brake;
    f32 drag;
    f32 decay;
    f32 unk_20[3];
    u32 unk_2C;
} MetalisDriveTuning;

typedef struct {
    f32 launch;
    f32 acceleration;
    f32 decay;
    f32 limit;
} FlingerLaunchAndDrive;

typedef struct {
    Vec3 scale;
    f32 height;
} TorsoAttachmentTransform;

typedef struct {
    f32 unk_00[2];
    u32 unk_08;
    u32 fade_time;
    f32 unk_10[3];
    u32 unk_1C[2];
    f32 unk_24[8];
    u32 unk_44;
} MuzzleTrailSettings;

typedef struct {
    u32 values[2];
    ResourceNames resources;
} SurvivalPresetWithResources;

typedef struct {
    f32 scale;
    f32 unk_04[5];
    u32 full_charge;
    u32 unk_1C;
    ResourceNames resources;
} ElectroChargeWithResources;

typedef struct {
    u16 extend;
    u16 retract;
    u8 unk_04[12];
    ResourceNames resources;
} SawAnimationWithResources;

typedef struct {
    MicrobotContactTable tables[1];
    ResourceNames resources;
} MicrobotContactTableWithResources;

typedef struct {
    MetalisContactTable tables[1];
    ResourceNames resources;
} MetalisContactTableWithResources;

typedef struct {
    MetalisContactTable tables[3];
    ResourceNames resources;
} WallContactWithResources;

typedef struct {
    f32 weights[8];
    char name[16];
} ShieldFilterWithName;

typedef struct {
    f32 values[5];
    u32 unk_14;
    ResourceNames resources;
} ActivationSettingsWithResources;

typedef struct {
    MuzzleTrailSettings trail;
    ResourceNames resources;
} MuzzleTrailWithResources;
