/* RAC5 role
 * Symbol: RENDEREFFECT_Bloom__FUcb
 * Name: RENDEREFFECT_Bloom
 * Kind: recovered
 * Subsystem: Graphics / Screen effects
 * Confidence: high
 * Behavior: Runs the bloom pass when it is enabled, a material bloomed in
 *   this frame or the caller forces it, and the threshold is not zero. It
 *   copies the frame into an auxiliary target with an alpha test at the
 *   threshold, reduces and blurs it through three smaller targets, adds these
 *   back together and, when display is enabled, draws the result over the back
 *   buffer in eight strips.
 * Evidence: The boot symbol table names this address, the switches
 *   g_bDoBloom and g_bShowBloom, and the helpers BLOOM_Downsample,
 *   BLOOM_BlurHV and BLOOM_Upsample that it calls once per level. The meaning
 *   of the raw register values written to the display list is not established
 *   here.
 * Scope: SCUS_976.15, BOOT 0x01E7E000, one placement
 */

/* USA boot 0x01E7E000, 1828 bytes. */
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

static inline void StartPacket(DLIB_DISPLIST *list)
{
    unsigned int *command;

    *(PacketTag *)list->tag = g_cntTag;
    command = list->current;
    command[0] = 0;
    command[1] = 0;
    command[2] = 0;
    command[3] = 0x13000000;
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
typedef struct {
    unsigned int value;
} PackedColor;

extern PackedColor bloomCompositeColor;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *, unsigned long);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetBloomWrite__Fb(int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int enable, int method, unsigned int ref);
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

extern unsigned char g_bDoBloom;
extern unsigned char g_MaterialHasBloomedThisFrame;
extern unsigned char g_bBloomDoTexFlush;
extern unsigned char g_bShowBloom;
extern PackedColor bloomColorVal;
extern unsigned int g_UpscaleAlpha;
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);

void RENDEREFFECT_Bloom__FUcb(unsigned char threshold, int force)
{
    RenderTarget targets[4];
    DLIB_DISPLIST *list;
    unsigned int address;
    unsigned int format;
    unsigned int i;
    unsigned int strip;
    unsigned int column;
    unsigned int level;
    unsigned int source;
    unsigned int part;
    float width;

    if (!g_bDoBloom)
        return;
    if (!g_MaterialHasBloomedThisFrame && !force)
        return;
    if (!threshold)
        return;
    list = g_displist;
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    SYSTEM_SetBloomWrite__Fb(0);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexOffset__Q34scee3Psp2Guff(0.0f, 0.0f);
    FlushTexTransform__Q34scee3Psp2Guv();
    gRT_AuxBuffer.width = 256;
    gRT_AuxBuffer.height = 256;
    address = gRT_AuxBuffer.address;
    format = gRT_AuxBuffer.format;
    targets[0] = gRT_AuxBuffer;
    targets[0].address = 0;
    for (i = 1; i < 4; i++) {
        targets[i].field00 = address;
        targets[i].address = 0;
        targets[i].format = format;
        targets[i].width = targets[i - 1].width / 2;
        targets[i].height = targets[i - 1].height / 2;
        address += targets[i].width * targets[i].height * 2;
    }
    gRT_BackBuffer.height = 512;
    if (force)
        VRAM_RenderFrom__FP12RenderTargetb(&gRT_BackBuffer, 0);
    else
        VRAM_RenderFrom__FP12RenderTargetb(&gRT_BackBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_AuxBuffer, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044UL);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 1);
    SYSTEM_SetBlendEnabled__Fb(1);
    for (strip = 0; strip < 4; strip++)
        UTIL_DrawFlatShadedRect__FssssUiUi(strip * 64, 0, 64, 256, 0xFF000000, 0xFFFFFF);
    SYSTEM_SetBlendEnabled__Fb(1);
    if (force)
        SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    else
        SYSTEM_SetAlphaTestMode__FbUcUi(1, threshold, 5);
    for (column = 0; column < 8; column++) {
        UTIL_DrawTexturedRect__FssssffffUiUi(column * 32, 0, 32, 208,
            (float)column * 64.0f + 0.5f, 0.5f, (float)(column + 1) * 64.0f + 0.5f, 416.5f,
            0xFFFFFFFF, 0xFFFFFF);
    }
    gRT_BackBuffer.height = 416;
    SYSTEM_SetAlphaTestMode__FbUcUi(0, 128, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000044UL);
    SYSTEM_SetBloomWrite__Fb(1);
    for (level = 1; level < 4; level++) {
        BLOOM_Downsample__FP12RenderTargetT0(&targets[level - 1], &targets[level]);
        StartPacket(list);
        BLOOM_BlurHV__FP12RenderTargetUi(&targets[level], bloomColorVal.value);
        StartPacket(list);
    }
    for (source = 3; source != 0; source--)
        BLOOM_Upsample__FP12RenderTargetT0Ui(&targets[source], &targets[0], g_UpscaleAlpha);
    if (g_bBloomDoTexFlush) {
        dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
        dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 1, 0x3F);
        dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    }
    SYSTEM_SetBloomWrite__Fb(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x48);
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_AuxBuffer, 1);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_BackBuffer, 0);
    StartPacket(list);
    if (g_bShowBloom) {
        width = gRT_AuxBuffer.width * 0.125f;
        for (part = 0; part < 8; part++) {
            UTIL_DrawTexturedRect__FssssffffUiUi(part * 64, 0, 64, 416,
                (float)part * width + 0.5f, 0.5f, (float)(part + 1) * width + 0.5f,
                gRT_AuxBuffer.height * 0.8125f + 0.5f, bloomCompositeColor.value, 0xFFFFFF);
        }
        StartPacket(list);
    }
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
}
