/* USA boot 0x01E830E8. Isolated gnu-ee-trial/pinned body 1872 bytes.
 * First differing word at +0x0.
 * Recover the original individual GS register field updates and the provenance of the
 * depth-format switch before another profile attempt.
 */
/* SCUS_976.15 GS settings and optional draw-environment submission. */
typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned long long u64;

typedef struct RenderTarget {
    uint base;
    uint depth_base;
    ushort width;
    ushort height;
    uint field0c;
    uint format;
} RenderTarget;

typedef struct {
    u64 prefix[10];
    u64 draw[2][30];
} GsDoubleBuffer;

typedef struct {
    u64 test;
    u64 test_id;
    u64 alpha;
    uint fog_color;
    uint field1c;
    u64 clamp;
    u64 clamp_id;
    u64 second_test;
    u64 second_test_id;
} GsEffectCommands;

typedef struct {
    uint color[4];
    float uv_min[2];
    uint uv_min_reserved[2];
    int xy_min[2];
    uint z_min;
    uint w_min;
    float uv_max[2];
    uint uv_max_reserved[2];
    int xy_max[2];
    uint z_max;
    uint w_max;
} GsRect;

typedef struct {
    u64 prim;
    u64 prim_id;
    u64 frame;
    u64 frame_id;
    ushort xy_offset[4];
    u64 xy_offset_id;
    u64 zbuf;
    u64 zbuf_id;
    u64 scissor;
    u64 scissor_id;
    u64 test;
    u64 test_id;
    GsEffectCommands first;
    GsRect first_rect;
    GsEffectCommands second;
    GsRect second_rect;
    u64 last_test;
    u64 last_test_id;
    uint circuit_enable;
    uint field194;
    u64 dispfb1;
    u64 display1;
    u64 dispfb2;
    u64 display2;
    u64 background;
    uint frame_base;
    uint draw_base;
    uint depth_base;
    uint field1cc;
    uint depth_mask;
    uint field1d4;
} GsSettings;

extern GsSettings g_GSSettings;
extern void sceGsResetGraph(short, short, short, short);
extern void sceGsSetDefDBuff(GsDoubleBuffer *, short, short, short, short, short, short);
extern void FlushCache(int);
extern int sceGsSyncV(int);
extern int sceGsPutDrawEnv(u64 *);
extern void sceGsSyncPath(int, int);
extern void exit(int) __attribute__((noreturn));

static __inline__ u64 display_register(u64 previous, int progressive, int magnification,
                                       ushort height)
{
    if (progressive)
        previous = (previous & 0xfffff000e0000000ULL) | 0x832132 | 0x4ff00000000ULL;
    else
        previous = (previous & 0xfffff000e0000000ULL) |
                   0x32290 | ((u64)magnification << 23) | 0x9ff00000000ULL;
    return (previous & 0xff800fffffffffffULL) | (((u64)(height - 1) & 0x7ff) << 44);
}

void SYSTEM_InitGSSettings__FP12RenderTargetT0bUiT2(RenderTarget *display,
                                                      RenderTarget *draw,
                                                      int progressive, uint mode,
                                                      int clear_buffers)
{
    GsDoubleBuffer buffers;
    GsSettings *gs = &g_GSSettings;
    uint format = display->format;
    int magnification;
    int x;
    int y;
    u64 display_fb;

    if (mode == 3) {
        progressive = 0;
        display->height = 512;
    }
    display->width = progressive ? 640 : 512;
    if (progressive)
        sceGsResetGraph(0, 0, 0x50, 1);
    else
        sceGsResetGraph(0, 1, (short)mode, 0);

    if (clear_buffers) {
        sceGsSetDefDBuff(&buffers, 0, 640, 448, 2, 0x31, 1);
        FlushCache(0);
        sceGsSyncV(0);
        sceGsPutDrawEnv(buffers.draw[0]);
        sceGsSyncPath(0, 0);
        sceGsPutDrawEnv(buffers.draw[1]);
        sceGsSyncPath(0, 0);
    }

    switch (display->width) {
    case 256: magnification = 9; break;
    case 320: magnification = 7; break;
    case 384: magnification = 6; break;
    case 512: magnification = 4; break;
    case 640: magnification = 3; break;
    default: exit(0);
    }

    gs->field1d4 = 1;
    gs->depth_mask = 0xffffff;
    gs->frame_base = display->base >> 13;
    gs->draw_base = draw->base >> 13;
    gs->depth_base = draw->depth_base >> 13;
    gs->field1cc = 0x5f0;

    gs->prim_id = 0xe;
    gs->frame_id = 0x4c;
    gs->prim = (gs->prim & 0x3fffffff0000ULL) | 0x1000000000000006ULL;
    gs->xy_offset_id = 0x18;
    gs->frame = (gs->frame & 0xc0c0fe00) | (display->base & 0x1ff) |
                (((uint)(display->width >> 6) & 0x3f) << 16) | ((format & 0x3f) << 24);
    x = (2048 - (display->width >> 1)) * 16;
    gs->xy_offset[0] = x;
    gs->zbuf_id = 0x4e;
    gs->zbuf = (gs->zbuf & 0xfffffffef0fffe00ULL) |
               ((draw->depth_base >> 13) & 0x1ff) | 0x1000000;
    gs->scissor_id = 0x40;
    y = (2048 - (display->height >> 1)) * 16;
    gs->xy_offset[2] = y;
    gs->scissor = (gs->scissor & 0xf800f800f800f800ULL) |
                  (((u64)(display->width - 1) & 0x7ff) << 16) |
                  (((u64)(display->height - 1) & 0x7ff) << 48);
    gs->test_id = 0x47;
    gs->first.second_test_id = 0x47;
    gs->test = (gs->test & 0xfffffffffff90000ULL) | 0x503f2;
    gs->first.alpha = (gs->first.alpha & 0x7fffffff0000ULL) | 0x702b400000000001ULL;
    gs->first.second_test = (gs->first.second_test & 0xfffffffffff90000ULL) | 0x30000;
    gs->first.clamp = 0x8000000064ULL;
    gs->first.fog_color = 0xe52521ee;
    gs->first.clamp_id = 0x42;
    gs->first.test_id = 0x1a;
    gs->first.test |= 1;
    gs->first_rect.color[0] = 0x80;
    gs->first_rect.color[1] = 0x80;
    gs->first_rect.color[2] = 0x80;
    gs->first_rect.color[3] = 0x80;
    gs->first_rect.uv_min[0] = 0.0009765625f;
    gs->first_rect.uv_min[1] = 0.0009765625f;
    gs->first_rect.uv_min_reserved[0] = 0;
    gs->first_rect.uv_min_reserved[1] = 0;
    gs->first_rect.xy_min[0] = x;
    gs->first_rect.xy_min[1] = y;
    gs->first_rect.z_min = 0;
    gs->first_rect.w_min = 0;
    gs->first_rect.uv_max[0] = 1.0009765625f;
    gs->first_rect.uv_max[1] = 0.8134765625f;
    gs->first_rect.uv_max_reserved[0] = 0;
    gs->first_rect.uv_max_reserved[1] = 0;
    gs->first_rect.xy_max[0] = ((display->width >> 1) + 2048) * 16;
    gs->first_rect.xy_max[1] = ((display->height >> 1) + 2048) * 16;
    gs->first_rect.z_max = 0;
    gs->first_rect.w_max = 0;

    gs->second.alpha = (gs->second.alpha & 0x7fffffff8000ULL) | 0x702b400000008001ULL;
    gs->second.second_test = (gs->second.second_test & 0xfffffffffff90000ULL) | 0x30000;
    gs->second.test = (gs->second.test & 0xfffffffffff90000ULL) | 0x50000;
    gs->second.clamp_id = 0x42;
    gs->second.fog_color = 0xe52521ee;
    gs->second.clamp = 0x4000000064ULL;
    gs->second.test_id = 0x47;
    gs->second.second_test_id = 0x47;
    gs->second_rect.color[0] = 0x80;
    gs->second_rect.color[1] = 0x80;
    gs->second_rect.color[2] = 0x80;
    gs->second_rect.color[3] = 0x50;
    gs->second_rect.uv_min[0] = 0.0009765625f;
    gs->second_rect.uv_min[1] = 0.001953125f;
    gs->second_rect.uv_min_reserved[0] = 0;
    gs->second_rect.uv_min_reserved[1] = 0;
    gs->second_rect.xy_min[0] = x;
    gs->second_rect.xy_min[1] = y;
    gs->second_rect.z_min = 0;
    gs->second_rect.w_min = 0;
    gs->second_rect.uv_max[0] = 1.0009765625f;
    gs->second_rect.uv_max[1] = 0.814453125f;
    gs->second_rect.uv_max_reserved[0] = 0;
    gs->second_rect.uv_max_reserved[1] = 0;
    gs->second_rect.xy_max[0] = ((display->width >> 1) + 2048) * 16;
    gs->second_rect.xy_max[1] = ((display->height >> 1) + 2048) * 16;
    gs->second_rect.z_max = 0;
    gs->second_rect.w_max = 0;

    gs->last_test_id = 0x47;
    gs->last_test = (gs->last_test & 0xfffffffffff90000ULL) | 0x50000;
    gs->circuit_enable = 0x22;
    display_fb = (display->base & 0x1ff) | (((u64)(display->width >> 6) & 0x3f) << 9);
    gs->dispfb1 = (gs->dispfb1 & 0xffc00000fff00000ULL) | display_fb;
    gs->display1 = display_register(gs->display1, progressive, magnification, display->height);
    gs->dispfb2 = (gs->dispfb2 & 0xffc00000fff00000ULL) | display_fb;
    gs->display2 = display_register(gs->display2, progressive, magnification, display->height);
    gs->background = 0;
}
