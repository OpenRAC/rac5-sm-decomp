/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u8 unk_00[64];
    u32 first;
    u8 unk_44[12];
} GuardPacket;

typedef struct {
    Vec3 direction[5];
    u8 unk_3C[12];
} RiotDirections;

typedef struct {
    s32 kind;
    Vec3 offset;
} BreakPiece;

typedef struct {
    f32 weights[4];
} CurveRow;

typedef struct {
    Vec3 points[21];
    u8 unk_FC[124];
} StatuePoints;

typedef struct {
    f32 start;
    f32 speed;
    u32 update;
    u32 enter;
    u8 last;
    u8 carries;
    u8 ends;
    u8 pad_13[1];
} PlatformStage;

typedef struct {
    PlatformStage stages[5];
    u8 unk_64[4];
} PlatformStages;
