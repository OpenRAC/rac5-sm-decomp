/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    UiColorFade blend;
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
