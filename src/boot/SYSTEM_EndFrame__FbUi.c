/* RAC5 role
 * Symbol: SYSTEM_EndFrame__FbUi
 * Name: SYSTEM_EndFrame
 * Kind: recovered
 * Subsystem: System / Frame loop
 * Confidence: high
 * Behavior: Ends a frame. It draws a one pixel black border, closes the
 *   display list, waits for the graphics chip and resets the transfer channels
 *   after 1000 failed polls, then swaps the frame buffers, sends the display
 *   list, counts the frame and restores the default render state. It finishes
 *   by clearing the new back buffer in eight stripes with g_ENG_ClearColor.
 * Evidence: The boot symbol table names this function and its callees:
 *   STAT_EndFrame, customGsSyncPath, VRAM_SwapFrameBuffers, SYSTEM_SwapFrame,
 *   dlib_displist_db_send_dma and STAT_BeginFrame. The first parameter is not
 *   read.
 * Scope: SCUS_976.15, BOOT 0x01E848A8, one placement
 */

/* USA boot 0x01E848A8, 788 bytes. */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    unsigned char word[16];
} Packet;

typedef struct {
    Packet *start;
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
} RenderTarget;

struct GSSettings;

extern DisplayState db_dlist;
extern RenderTarget gRT_BackBuffer;
extern MATRIX4 g_projection;
extern struct GSSettings g_GSSettings;
extern unsigned int g_LastDListSize;
extern int D_01EF57BC;
extern unsigned int g_ENG_ClearColor;
extern int cur_MC;
extern unsigned char g_bInFrame;

extern void STAT_CPU_DONE__Fv(void);
extern void STAT_EndFrame__Fv(void);
extern void STAT_BeginFrame__Fv(void);
extern void STAT_GPU_DONE__FUi(unsigned int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const MATRIX4 *);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int, int, unsigned int);
extern void SYSTEM_SetBlendEnabled__Fb(unsigned char);
extern void SYSTEM_SetBloomWrite__Fb(int);
extern void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(struct GSSettings *, int, int, int, int, unsigned int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *, unsigned long);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *, unsigned long, unsigned long);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(DisplayState *);
extern void UTIL_DrawFlatShadedRect__FssssUiUi(short, short, short, short, unsigned int, unsigned int);
extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *, int);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void VRAM_SwapFrameBuffers__Fb(int);
extern void TEXMGR_Soil__Fv(void);
extern void FlushCache(int);
extern int customGsSyncPath__FiUs(int, unsigned short);
extern int DelayThread(int);
extern int sceDmaReset(int);
extern void sceGsResetPath(void);

void SYSTEM_EndFrame__FbUi(int swap, unsigned int color)
{
    unsigned short height;
    unsigned int tries;
    unsigned int i;
    int busy;

    STAT_CPU_DONE__Fv();
    STAT_EndFrame__Fv();
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&g_projection);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.current, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 1, 1);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    UTIL_DrawFlatShadedRect__FssssUiUi(gRT_BackBuffer.width - 1, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    UTIL_DrawFlatShadedRect__FssssUiUi(0, gRT_BackBuffer.height - 1, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    height = gRT_BackBuffer.height;
    gRT_BackBuffer.height = 512;
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_BackBuffer, 1);
    gRT_BackBuffer.height = height;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(db_dlist.current);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(db_dlist.current, 0, 0x61);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(db_dlist.current);

    CpuSync();
    FlushCache(0);
    tries = 0;
    do {
        busy = customGsSyncPath__FiUs(1, 0);
        tries++;
        DelayThread(80);
        if (tries >= 1000) {
            sceDmaReset(1);
            sceGsResetPath();
            busy = customGsSyncPath__FiUs(0, 0);
        }
    } while (busy != 0);

    STAT_GPU_DONE__FUi(g_LastDListSize);
    VRAM_SwapFrameBuffers__Fb(1);
    SYSTEM_SwapFrame__FP10GSSettingsiiibUi(&g_GSSettings, D_01EF57BC, 1, 1, 0, color);
    g_LastDListSize = (((char *)db_dlist.current->write - (char *)db_dlist.current->start) >> 4) * 16;
    g_bInFrame = 0;
    dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(&db_dlist);
    TEXMGR_Soil__Fv();
    cur_MC = -1;
    D_01EF57BC++;
    STAT_BeginFrame__Fv();
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_BackBuffer, 0);
    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 1);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 1);
    SYSTEM_SetBlendEnabled__Fb(1);
    SYSTEM_SetBloomWrite__Fb(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.current, 0x2A);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.current, 0, 0);
    for (i = 0; i < 8; i++)
        UTIL_DrawFlatShadedRect__FssssUiUi(i * 64, 0, 64, 416, g_ENG_ClearColor, 0);
}
