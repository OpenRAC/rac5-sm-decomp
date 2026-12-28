/* Records of the initialised data. Field names state what the code shows; unk_XX is the byte offset. */

typedef struct {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
} MovieBounds;

typedef struct {
    s16 x;
    u8 unk_02[10];
    s16 y;
} MovieOverlayPosition;

typedef struct {
    u32 from;
    u32 to;
    f32 value;
    f32 minimum;
    f32 maximum;
    f32 rise;
    f32 fall;
    u8 rising;
    u8 pad_1D[3];
    s32 mode;
    s32 ticks;
} UiColorFade;

typedef struct {
    s32 two_glyphs;
    s32 three_glyphs;
} HangulVowelLayout;

typedef struct {
    s32 sprite;
    s32 bounds;
    s32 button;
    u32 unk_0C;
    s32 text_anchor;
    u32 unk_14;
} MessagePanelLayout;

typedef struct {
    void **entries;
    u32 unk_04;
    s32 index;
    u32 unk_0C[4];
    u32 color;
} FrontendSelectionMenu;
