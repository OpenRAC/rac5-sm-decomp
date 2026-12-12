/* USA BOOT RENDEREFFECT_HDR__Fv at 0x01E7E728, 1672 body bytes.
 * 12 December 2026, gnu-ee-trial -O2 -G0, GNU as and isolated SN link:
 * 1656 compiled bytes, 361 differing words including the missing suffix.
 * The first differing byte moves from +0xD4 to +0xDA.
 * VRAM_InitGraphics uses the same dimension fields and halfword at +0x0C.
 * The pyramid advances an unsigned index from one to four. Recover the
 * separate address and format cursors before retrying the loop. No credit.
 */
/* SCUS_976.15 HDR pass with optional display of the render-target pyramid. */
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
    unsigned short field0C;
    unsigned short field0E;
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
    unsigned int i;

    gRT_AuxBuffer.width = 256;
    gRT_AuxBuffer.height = 256;
    targets[0] = gRT_AuxBuffer;
    for (i = 1; i < 4; ++i) {
        RenderTarget *target = &targets[i];
        target->field00 = address;
        target->address = 0;
        target->format = format;
        target->width = targets[i - 1].width >> 1;
        target->height = targets[i - 1].height >> 1;
        address += (unsigned int)target->width * target->height * 2;
    }
}

extern unsigned int g_HDR_SubColor;
extern unsigned int g_HDR_AccumColor;
extern unsigned int g_HDR_UpscaleAlpha;
extern unsigned char g_HDR_showbuf;
extern void DrawRenderTarget__FUiUiP12RenderTarget(unsigned int, unsigned int, RenderTarget *);

void RENDEREFFECT_HDR__Fv(void)
{
    DLIB_DISPLIST *list = g_displist;
    RenderTarget targets[4];
    unsigned int i;

    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    SYSTEM_SetBloomWrite__Fb(0);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexOffset__Q34scee3Psp2Guff(0.0f, 0.0f);
    FlushTexTransform__Q34scee3Psp2Guv();
    SYSTEM_SetBloomWrite__Fb(1);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000068UL);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 512, 416, 0x9f000000, 0xffffff);

    make_pyramid(targets);
    gRT_BackBuffer.height = 512;
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_BackBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_AuxBuffer, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044UL);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 1);
    SYSTEM_SetBlendEnabled__Fb(1);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 256, 256, 0xff000000, 0xffffff);
    SYSTEM_SetBlendEnabled__Fb(1);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    UTIL_DrawTexturedRect__FssssffffUiUi(0, 0, 256, 208, 0.5f, 0.5f, 512.5f,
        416.5f, 0xffffffff, 0xffffff);
    gRT_BackBuffer.height = 416;
    SYSTEM_SetAlphaTestMode__FbUcUi(0, 128, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000042UL);
    start_packet(list);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 256, 256, g_HDR_SubColor, 0xffffff);
    start_packet(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044UL);
    SYSTEM_SetBloomWrite__Fb(1);
    for (i = 1; i < 4; ++i) {
        BLOOM_Downsample__FP12RenderTargetT0(&targets[i - 1], &targets[i]);
        start_packet(list);
        BLOOM_BlurHV__FP12RenderTargetUi(&targets[i], g_HDR_AccumColor);
        start_packet(list);
    }
    for (i = 3; i != 0; --i)
        BLOOM_Upsample__FP12RenderTargetT0Ui(&targets[i], &targets[0], g_HDR_UpscaleAlpha);
    SYSTEM_SetBloomWrite__Fb(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x48);
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_AuxBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_BackBuffer, 0);
    start_packet(list);
    UTIL_DrawTexturedRect__FssssffffUiUi(0, 0, 512, 416, 0.5f, 0.5f,
        (float)gRT_AuxBuffer.width + 0.5f, (float)gRT_AuxBuffer.height * 0.8125f + 0.5f,
        bloomCompositeColor, 0xffffff);
    start_packet(list);
    if (g_HDR_showbuf) {
        unsigned int x = 0;
        for (i = 0; i < 4; ++i) {
            DrawRenderTarget__FUiUiP12RenderTarget(x, 30, &targets[i]);
            x += targets[i].width + 2;
        }
    }
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
}
