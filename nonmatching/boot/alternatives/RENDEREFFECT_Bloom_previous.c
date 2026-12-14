/* USA BOOT Bloom at 0x01E7E000. Retain the previous pyramid level,
 * fetch the display list after the early exits and scale the width once
 * before drawing the eight strips. Pinned -O2 -G0, GNU as and isolated
 * SN link give 1792 of 1828 bytes with 414 differing words from +0x08.
 * Check the frame layout and separate address and format cursors.
 * No matching credit.
 */
/* SCUS_976.15 bloom pass and its three reduced-resolution render targets. */
typedef struct DLIB_DISPLIST {
    unsigned int unknown;
    unsigned int *current;
    unsigned int *tag;
} DLIB_DISPLIST;

typedef struct {
    unsigned int words[4];
} PacketTag;

extern DLIB_DISPLIST *g_displist;
extern const PacketTag g_cntTag;

static __inline__ void start_packet(DLIB_DISPLIST *list)
{
    unsigned int *command;

    *(PacketTag *)list->tag = g_cntTag;
    command = list->current;
    command[3] = 0x13000000;
    command[0] = 0;
    command[1] = 0;
    command[2] = 0;
    list->current += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = list->current;
    list->current += 4;
}

typedef struct RenderTarget {
    unsigned int field00;
    unsigned int address;
    unsigned short width;
    unsigned short height;
    unsigned int field0c;
    unsigned int format;
} RenderTarget;

extern RenderTarget gRT_AuxBuffer;
extern RenderTarget gRT_BackBuffer;
extern unsigned int bloomCompositeColor;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DLIB_DISPLIST *, int, int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *, unsigned long);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetBloomWrite__Fb(int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int, unsigned char, unsigned int);
extern void SYSTEM_SetBlendEnabled__Fb(int);
extern void TexScale__Q34scee3Psp2Guff(float, float);
extern void TexOffset__Q34scee3Psp2Guff(float, float);
extern void FlushTexTransform__Q34scee3Psp2Guv(void);
extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *, int);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void UTIL_DrawFlatShadedRect__FssssUiUi(short, short, short, short, unsigned int, unsigned int);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short, short, short, short,
    float, float, float, float, unsigned int, unsigned int);
extern void BLOOM_Downsample__FP12RenderTargetT0(RenderTarget *, RenderTarget *);
extern void BLOOM_BlurHV__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void BLOOM_Upsample__FP12RenderTargetT0Ui(RenderTarget *, RenderTarget *, unsigned int);

static __inline__ void make_pyramid(RenderTarget *targets)
{
    unsigned int address = gRT_AuxBuffer.address;
    unsigned int format = gRT_AuxBuffer.format;
    RenderTarget *previous = targets;
    unsigned int i;

    gRT_AuxBuffer.height = 256;
    gRT_AuxBuffer.width = 256;
    targets[0] = gRT_AuxBuffer;
    targets[0].address = 0;
    for (i = 1; i < 4; ++i) {
        RenderTarget *target = &targets[i];
        target->field00 = address;
        target->address = 0;
        target->format = format;
        target->width = previous->width >> 1;
        target->height = previous->height >> 1;
        address += (unsigned int)target->width * target->height * 2;
        previous = target;
    }
}

extern unsigned char g_bDoBloom;
extern unsigned char g_MaterialHasBloomedThisFrame;
extern unsigned char g_bBloomDoTexFlush;
extern unsigned char g_bShowBloom;
extern unsigned int bloomColorVal;
extern unsigned int g_UpscaleAlpha;
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);

void RENDEREFFECT_Bloom__FUcb(unsigned char threshold, int force)
{
    DLIB_DISPLIST *list;
    RenderTarget targets[4];
    unsigned int i;

    if (!g_bDoBloom || (!g_MaterialHasBloomedThisFrame && !force) || !threshold)
        return;
    list = g_displist;
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    SYSTEM_SetBloomWrite__Fb(0);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexOffset__Q34scee3Psp2Guff(0.0f, 0.0f);
    FlushTexTransform__Q34scee3Psp2Guv();
    make_pyramid(targets);
    gRT_BackBuffer.height = 512;
    if (force)
        VRAM_RenderFrom__FP12RenderTargetb(&gRT_BackBuffer, 0);
    else
        VRAM_RenderFrom__FP12RenderTargetb(&gRT_BackBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_AuxBuffer, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044UL);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 1);
    SYSTEM_SetBlendEnabled__Fb(1);
    for (i = 0; i < 4; ++i)
        UTIL_DrawFlatShadedRect__FssssUiUi(i * 64, 0, 64, 256, 0xff000000, 0xffffff);
    SYSTEM_SetBlendEnabled__Fb(1);
    if (force)
        SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    else
        SYSTEM_SetAlphaTestMode__FbUcUi(1, threshold, 5);
    for (i = 0; i < 8; ++i) {
        float u0 = (float)i * 64.0f + 0.5f;
        float u1 = (float)(i + 1) * 64.0f + 0.5f;
        UTIL_DrawTexturedRect__FssssffffUiUi(i * 32, 0, 32, 208,
            u0, 0.5f, u1, 416.5f, 0xffffffff, 0xffffff);
    }

    gRT_BackBuffer.height = 416;
    SYSTEM_SetAlphaTestMode__FbUcUi(0, 128, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044UL);
    SYSTEM_SetBloomWrite__Fb(1);
    for (i = 1; i < 4; ++i) {
        BLOOM_Downsample__FP12RenderTargetT0(&targets[i - 1], &targets[i]);
        start_packet(list);
        BLOOM_BlurHV__FP12RenderTargetUi(&targets[i], bloomColorVal);
        start_packet(list);
    }
    for (i = 3; i != 0; --i)
        BLOOM_Upsample__FP12RenderTargetT0Ui(&targets[i], &targets[0], g_UpscaleAlpha);
    if (g_bBloomDoTexFlush) {
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 1, 0x3f);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    }
    SYSTEM_SetBloomWrite__Fb(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x48);
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_AuxBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_BackBuffer, 0);
    start_packet(list);
    if (g_bShowBloom) {
        float step = (float)gRT_AuxBuffer.width * 0.125f;
        for (i = 0; i < 8; ++i) {
            float u0 = (float)i * step + 0.5f;
            float u1 = (float)(i + 1) * step + 0.5f;
            float v1 = (float)gRT_AuxBuffer.height * 0.8125f + 0.5f;
            UTIL_DrawTexturedRect__FssssffffUiUi(i * 64, 0, 64, 416,
                u0, 0.5f, u1, v1, bloomCompositeColor, 0xffffff);
        }
        start_packet(list);
    }
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
}
