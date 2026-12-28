/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    void *volume;
    u32 mask;
} TriggerVolumeMask;

typedef struct {
    void *active;
} WorldBackupSlot;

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
    void *sound;
} ResolvedSoundSlot;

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
    u32 unk_04[2];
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
    void *current;
} CameraStateSlot;

typedef struct {
    void *table;
} GrindRailTableSlot;
