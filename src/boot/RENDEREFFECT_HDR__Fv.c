/* RAC5 role
 * Symbol: RENDEREFFECT_HDR__Fv
 * Name: RENDEREFFECT_HDR
 * Kind: recovered
 * Subsystem: Graphics / Screen effects
 * Confidence: high
 * Behavior: Runs the high dynamic range glow. It copies the back buffer at
 *   half size into the auxiliary buffer, subtracts g_HDR_SubColor, then
 *   shrinks and blurs the picture through three smaller targets that it lays
 *   out behind the auxiliary buffer, adds them back together and blends the
 *   result over the back buffer with bloomCompositeColor. When g_HDR_showbuf
 *   is set it also draws the four targets on the screen.
 * Evidence: The boot symbol table names this function, its colour globals
 *   and every callee: BLOOM_Downsample, BLOOM_BlurHV, BLOOM_Upsample,
 *   VRAM_RenderFrom, VRAM_RenderTo and DrawRenderTarget.
 * Scope: SCUS_976.15, BOOT 0x01E7E728, one placement
 */

/* USA boot 0x01E7E728, 1672 bytes. */
typedef struct {
    unsigned int word[4];
} Packet;

typedef struct {
    int pad00;
    Packet *write;
    Packet *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *current;
} DisplayState;

typedef struct {
    unsigned int buffer;
    unsigned int next;
    unsigned short width;
    unsigned short height;
    unsigned short stride;
    unsigned short pad0E;
    unsigned int format;
} RenderTarget;

typedef union {
    unsigned int rgba;
    unsigned char channel[4];
} Color;

extern DisplayState db_dlist;
extern Packet g_cntTag;
extern RenderTarget gRT_AuxBuffer;
extern RenderTarget gRT_BackBuffer;
extern Color bloomCompositeColor;
extern Color g_HDR_SubColor;
extern Color g_HDR_AccumColor;
extern unsigned int g_HDR_UpscaleAlpha;
extern unsigned char g_HDR_showbuf;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *, unsigned long, unsigned long);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *, unsigned long);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetBloomWrite__Fb(int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int, int, unsigned int);
extern void SYSTEM_SetBlendEnabled__Fb(unsigned char);
extern void TexScale__Q34scee3Psp2Guff(float, float);
extern void TexOffset__Q34scee3Psp2Guff(float, float);
extern void FlushTexTransform__Q34scee3Psp2Guv(void);
extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *, int);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void UTIL_DrawFlatShadedRect__FssssUiUi(short, short, short, short, unsigned int, unsigned int);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short, short, short, short, float, float, float, float,
                                                 unsigned int, unsigned int);
extern void BLOOM_Downsample__FP12RenderTargetT0(RenderTarget *, RenderTarget *);
extern void BLOOM_BlurHV__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void BLOOM_Upsample__FP12RenderTargetT0Ui(RenderTarget *, RenderTarget *, unsigned int);
extern void DrawRenderTarget__FUiUiP12RenderTarget(unsigned int, unsigned int, RenderTarget *);

static inline void Flush(DisplayList *list)
{
    unsigned int *out;

    *list->tag = g_cntTag;
    out = list->write->word;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0x13000000;
    list->write++;
    *(unsigned short *)list->tag = 1;
    list->tag = list->write;
    list->write++;
}

void RENDEREFFECT_HDR__Fv(void)
{
    DisplayList *list = db_dlist.current;
    RenderTarget targets[4];
    unsigned int address;
    unsigned int format;
    unsigned int x;
    unsigned int i;

    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    SYSTEM_SetBloomWrite__Fb(0);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexOffset__Q34scee3Psp2Guff(0.0f, 0.0f);
    FlushTexTransform__Q34scee3Psp2Guv();
    SYSTEM_SetBloomWrite__Fb(1);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000068);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 512, 416, 0x9F000000, 0xFFFFFF);

    gRT_AuxBuffer.width = 256;
    gRT_AuxBuffer.height = 256;
    targets[0] = gRT_AuxBuffer;
    address = gRT_AuxBuffer.next;
    format = gRT_AuxBuffer.format;
    for (i = 1; i < 4; i++) {
        targets[i].buffer = address;
        targets[i].next = 0;
        targets[i].format = format;
        targets[i].width = targets[i - 1].width >> 1;
        targets[i].height = targets[i - 1].height >> 1;
        address += targets[i].width * targets[i].height * 2;
    }

    gRT_BackBuffer.height = 512;
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_BackBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_AuxBuffer, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 1);
    SYSTEM_SetBlendEnabled__Fb(1);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 256, 256, 0xFF000000, 0xFFFFFF);
    SYSTEM_SetBlendEnabled__Fb(1);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    UTIL_DrawTexturedRect__FssssffffUiUi(0, 0, 256, 208, 0.5f, 0.5f, 512.5f, 416.5f, 0xFFFFFFFF, 0xFFFFFF);
    gRT_BackBuffer.height = 416;
    SYSTEM_SetAlphaTestMode__FbUcUi(0, 0x80, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000042);
    Flush(list);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 256, 256, g_HDR_SubColor.rgba, 0xFFFFFF);
    Flush(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044);
    SYSTEM_SetBloomWrite__Fb(1);
    for (i = 1; i < 4; i++) {
        BLOOM_Downsample__FP12RenderTargetT0(&targets[i - 1], &targets[i]);
        Flush(list);
        BLOOM_BlurHV__FP12RenderTargetUi(&targets[i], g_HDR_AccumColor.rgba);
        Flush(list);
    }
    for (i = 3; i > 0; i--)
        BLOOM_Upsample__FP12RenderTargetT0Ui(&targets[i], targets, g_HDR_UpscaleAlpha);
    SYSTEM_SetBloomWrite__Fb(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x48);
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_AuxBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_BackBuffer, 0);
    Flush(list);
    UTIL_DrawTexturedRect__FssssffffUiUi(0, 0, 512, 416, 0.5f, 0.5f,
                                         gRT_AuxBuffer.width + 0.5f, gRT_AuxBuffer.height * 0.8125f + 0.5f,
                                         bloomCompositeColor.rgba, 0xFFFFFF);
    Flush(list);
    if (g_HDR_showbuf) {
        x = 0;
        for (i = 0; i < 4; i++) {
            DrawRenderTarget__FUiUiP12RenderTarget(x, 30, &targets[i]);
            x += targets[i].width + 2;
        }
    }
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
}
