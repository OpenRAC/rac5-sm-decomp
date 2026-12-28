/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    u32 unk_00;
    u32 unk_04;
    f32 weight;
    f32 minimum;
    f32 maximum;
    f32 rise;
    f32 fall;
    u8 increasing;
    u8 pad_1D[3];
    s32 state;
    s32 timer;
} MenuColorBlend;

typedef struct {
    MenuColorBlend blend;
    u8 unk_28[4];
} MenuSecondaryBlend;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
} PreviewPlacement;

typedef struct {
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;
    f32 near_plane;
    f32 far_plane;
} PreviewOrtho;

typedef struct {
    void **items;
    u8 unk_04[4];
    s32 current;
    u8 unk_0C[16];
    s32 result;
} MenuInputState;

typedef struct {
    f32 x;
    f32 y;
    f32 scale;
    f32 pivot;
    u8 turned;
    u8 pad_11[3];
} PreviewLayout;

typedef struct {
    PreviewLayout items[4];
} PreviewPage;

typedef struct {
    s32 entries[4];
} QuickSelectRow;
