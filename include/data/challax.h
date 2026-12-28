/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    s32 index;
    u32 tag;
    u8 unk_08[20];
} ShieldEntry;

typedef struct {
    u8 unk_00[20];
    f32 angle;
    u8 unk_18[16];
    ShieldEntry slots[3];
    u8 unk_7C[8];
    f32 cosine;
    f32 sine;
    u8 unk_8C[16];
} ShieldSetup;

typedef struct {
    u32 difficulty;
    f32 timer;
} DifficultyTimer;

typedef struct {
    DifficultyTimer entries[2];
    u8 unk_10[128];
} DifficultyTimers;

typedef struct {
    f32 height;
    u32 accept;
    u32 release;
    u32 attach;
    u32 unk_10;
    u32 key;
    u32 animation;
} HeadVariant;

typedef struct {
    s32 weapon;
    f32 height;
    f32 reach;
    s32 id;
} PickupPreset;

typedef struct {
    void *locate;
    void *release;
    u32 class_id;
    f32 radius;
} MedicHandler;

typedef struct {
    s32 joints[5];
    u8 unk_14[4];
} CarrierJoints;
