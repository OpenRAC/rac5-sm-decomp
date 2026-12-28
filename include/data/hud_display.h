/* Records of the initialised data. Field names state what the code shows. The suffix in unk_XX is the byte offset. */

typedef struct {
    f32 width;
    u8 unk_04[12];
} GaugeWidth;

typedef struct {
    u32 state;
    s32 previous;
    u32 request;
    u32 next;
    s32 locked;
    u8 unk_14[4];
    u32 color;
    u16 alpha;
    u8 unk_1E[2];
    s32 delay;
    f32 fade_in;
    f32 fade_out;
    f32 amount;
    u16 full_alpha;
    u8 unk_32[6];
} HudFadeSlot;
