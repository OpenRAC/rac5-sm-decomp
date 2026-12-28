/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    s32 signature;
    f32 ratios[4];
} KalidonSoundPreset;

typedef struct {
    f32 x;
    f32 z;
} GroundOffset;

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
    f32 gain;
    f32 damping;
    f32 max_step;
} WalkerSpring;

typedef struct {
    WalkerSpring spring;
    u8 unk_0C[12];
    f32 speed;
    u8 unk_1C[20];
} KalidonWalkerTuning;

typedef struct {
    Vec3 offset;
    u8 unk_0C[4];
} KalidonOffset;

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
    f32 low;
    f32 high;
} PieceRange;

typedef struct {
    PieceRange distance;
    PieceRange size;
    PieceRange time;
} PieceLaunch;

typedef struct {
    u8 unk_00[4];
    f32 fade;
    f32 gravity;
    u8 unk_0C[12];
} PieceMotion;
