/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    void *volume;
    u32 mask;
} TriggerVolumeMask;

typedef struct {
    u16 x;
    u16 y;
    u32 kind;
    u32 unk_08;
    s32 owner;
} OwnedMapIcon;

typedef struct {
    void *entries;
    u32 count;
} LevelOperationList;

typedef struct {
    u32 unk_00[4];
    void *callback;
} MenuCallbackSlot;

typedef struct {
    f32 low;
    f32 high;
    s32 animation;
    f32 start_frame;
    f32 end_frame;
    f32 unk_14;
    s32 side;
} MovementAnimationRange;

typedef struct {
    f32 speed;
    f32 gain;
    f32 damping;
    f32 pitch;
    f32 pitch_gain;
    f32 pitch_damping;
    f32 unk_18;
    f32 turn;
    f32 unk_20[5];
} FlightHandling;

typedef struct {
    u8 unk_00[72];
    u8 used;
    u8 unk_49[15];
} EffectPoolSlot;

typedef struct {
    f32 speed;
    f32 spread;
    f32 wide_spread;
    f32 size[3];
    s32 texture[3];
    u32 color[3];
    f32 life;
    s32 beam_kind;
    s32 wide_beam_kind;
    f32 width_low;
    f32 width_high;
    f32 push;
    f32 beam_life_low;
    f32 beam_life_high;
    f32 taper;
    u32 beam_color;
    u32 wide_beam_color;
    u16 beam_tag;
    u8 pad_5E[2];
    u16 wide_beam_tag;
    u8 pad_62[2];
} PlayerJetSettings;

typedef struct {
    Vec3 offset;
    u32 unk_0C[2];
} PlayerJetOffset;

typedef struct {
    f32 health;
    u32 unk_04;
} ControlledObjectSave;

typedef struct {
    f32 value;
    u8 unk_04[8];
} FloatSettingBlock;

typedef struct {
    f32 step;
    u32 unk_04[13];
} CameraSearchSettings;

typedef struct {
    f32 distance_limit;
    u32 unk_04;
} GridDistanceSettings;

typedef struct {
    f32 angle;
    u32 unk_04[4];
} SoundPreviewSettings;

typedef struct {
    u8 kind;
    u8 unk_01[3];
    s32 id;
    s32 secondary_id;
    s32 stage;
    s32 priority;
    s32 start_operation;
    u32 start_operand;
    u32 start_parameter;
    s32 finish_operation;
    u32 finish_operand;
    u32 finish_parameter;
} OperationHeader;

typedef struct {
    s32 label;
    u32 value;
    u8 unk_08[8];
} OperationFooter;

typedef struct {
    OperationHeader header;
    void *icons;
    OperationFooter footer;
} MapOperation;

typedef struct {
    s32 level;
    u32 threshold;
    s32 unk_08;
} PlayerLevelThreshold;

typedef struct {
    PlayerLevelThreshold entries[71];
    u8 unk_354[16];
} PlayerLevelTable;

typedef struct {
    u8 unk_00[48];
    ResourceNames resources;
} AssetCategoriesAfter48;

typedef struct {
    u8 unk_00[80];
    ResourceNames resources;
} AssetCategoriesAfter80;

typedef struct {
    u32 signatures[3];
    u8 unk_0C[4];
} ThreeSoundSignatures;

typedef struct {
    u32 signatures[2];
    u8 unk_08[240];
} EffectSoundSignatureBlock;

typedef struct {
    u8 unk_00[44];
    f32 longest;
    f32 shortest;
    u8 unk_34[20];
} TargetDelayBlock;

typedef struct {
    u32 kinds[3];
    u8 unk_0C[124];
} SetupKindsBlock;

typedef struct {
    u32 signatures[2];
    ResourceNames resources;
} OutpostSoundLookupBlock;

typedef struct {
    MotionSpring spring[2];
    f32 unk_18;
    u8 unk_1C[16];
} HorizontalPositionSettings;

typedef struct {
    u8 flag;
    u8 unk_01[14];
} LinkFlagStorage;

typedef struct {
    f32 scale;
    u8 unk_04[24];
} DayniProbeBlock;

typedef struct {
    u32 key;
    u32 value;
} KeyValuePair;

typedef struct {
    char *text;
} TextAddress;

typedef struct {
    u8 *bytes;
} ByteAddress;

typedef struct {
    s32 *values;
} IntegerAddress;

typedef struct {
    void *address;
    u8 unk_04[36];
} AddressBlock40;

typedef struct {
    void *address;
    u8 unk_04[28];
} AddressBlock32;

typedef struct {
    void *address;
    u8 unk_04[16];
} AddressBlock20;

typedef struct {
    void *address;
    u8 unk_04[4];
} AddressBlock8;

typedef struct {
    void *address;
    u8 unk_04[8];
} AddressBlock12;

typedef struct {
    void *address;
    u8 unk_04[12];
} AddressBlock16;

typedef struct {
    void *address;
    u8 unk_04[32];
} AddressBlock36;

typedef struct {
    void *address;
    u8 unk_04[44];
} AddressBlock48;

typedef struct {
    void *address;
    u8 unk_04[20];
} AddressBlock24;

typedef struct {
    void *address;
    u8 unk_04[48];
} AddressBlock52;

typedef struct {
    void *address;
    u8 unk_04[24];
} AddressBlock28;

typedef struct {
    void *address;
    u8 unk_04[56];
} AddressBlock60;

typedef struct {
    VectorSlot parameters;
    ResourceNames resources;
} KalidonOffsetWithResources;

typedef struct {
    DebrisLaunch parameters;
    ResourceNames resources;
} PieceLaunchWithResources;

typedef struct {
    u8 parameters[40];
    ResourceNames resources;
} GrindrailListSettingsWithResources;
