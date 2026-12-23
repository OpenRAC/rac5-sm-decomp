/* RAC5 role
 * Symbol: func_09E3E0
 * Name: SYSTEM_EndFrame
 * Kind: inferred
 * Subsystem: Rendering / Frame control
 * Confidence: high
 * Behavior: Ends the frame in progress. It resets the matrix and the depth
 *   state, draws a one-pixel black border around the back buffer, renders to
 *   the buffer with a height of 512 lines and closes the display list. It then
 *   waits until the graphics hardware is idle and resets it after a thousand
 *   tries, swaps the frame, sends the finished list and opens the next frame
 *   with a cleared back buffer drawn in eight columns.
 * Evidence: The named imports SYSTEM_SwapFrame, FlushCache, sceDmaReset and
 *   sceGsResetPath and the globals db_dlist, gRT_BackBuffer, g_ENG_ClearColor
 *   and g_bInFrame show the steps. The body has the same source shape as the
 *   boot function SYSTEM_EndFrame(bool, unsigned int); the first argument is
 *   not used.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x09E3E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x09E3E0 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
typedef struct {
    int unk0;
    int unk4;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    unsigned char *start;
    unsigned char *cur;
} DisplayList;

typedef struct {
    char pad_00[0x54];
    DisplayList *active;
} DisplayListDb;

typedef struct GSSettings GSSettings;

typedef struct {
    float m[16];
} Matrix;

extern RenderTarget gRT_BackBuffer;
extern DisplayListDb db_dlist;
extern Matrix D_001E0570;
extern GSSettings g_GSSettings;
extern unsigned int g_ENG_ClearColor;
extern unsigned char g_bInFrame;
extern int cur_MC;
extern int D_00286784;
extern int D_001E0640;

extern void func_09DF28(void);
extern void func_09E018(void);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(const Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void func_09F718(int enable);
extern void func_09F2A0(int enable, int reference, int mode);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *list, unsigned long state);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int u, int v);
extern void func_0A2670(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_0A2F78(RenderTarget *target, int flag);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *list, unsigned long value, unsigned long address);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *list);
extern void FlushCache(int operation);
extern int func_09E2D8(int mode, int timeout);
extern int DelayThread(int usec);
extern int sceDmaReset(int mode);
extern void sceGsResetPath(void);
extern void func_09DF78(unsigned int bytes);
extern void func_0A2B50(int swap);
extern void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(GSSettings *settings, int frame, int a, int b, int mode, unsigned int color);
extern void dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(DisplayListDb *db);
extern void func_09FEF0(void);
extern void func_09DFE8(void);
extern void func_0A2D00(RenderTarget *target, int state);
extern void func_09F3C0(int enable, int mode);
extern void func_09F8C8(int enable);
extern void func_09F808(int enable);

void func_09E3E0(int mode, unsigned int color)
{
    unsigned short height;
    unsigned int count;
    unsigned int column;
    int busy;

    func_09DF28();
    func_09E018();
    Gum_MatrixMode(5);
    Gum_LoadMatrix(&D_001E0570);
    func_09F718(0);
    func_09F2A0(1, 0, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.active, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.active, 1, 1);
    func_0A2670(0, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    func_0A2670(gRT_BackBuffer.width - 1, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    func_0A2670(0, 0, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    func_0A2670(0, gRT_BackBuffer.height - 1, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    height = gRT_BackBuffer.height;
    gRT_BackBuffer.height = 512;
    func_0A2F78(&gRT_BackBuffer, 1);
    gRT_BackBuffer.height = height;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(db_dlist.active);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(db_dlist.active, 0, 0x61);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(db_dlist.active);
    CpuSync();
    FlushCache(0);
    count = 0;
    do {
        busy = func_09E2D8(1, 0);
        count++;
        DelayThread(80);
        if (count >= 1000) {
            sceDmaReset(1);
            sceGsResetPath();
            busy = func_09E2D8(0, 0);
        }
    } while (busy != 0);
    func_09DF78(D_00286784);
    func_0A2B50(0);
    SYSTEM_SwapFrame__FP10GSSettingsiiibUi(&g_GSSettings, D_001E0640, 1, 1, 0, color);
    D_00286784 = ((db_dlist.active->cur - db_dlist.active->start) >> 4) * 16;
    g_bInFrame = 0;
    dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(&db_dlist);
    func_09FEF0();
    cur_MC = -1;
    D_001E0640++;
    func_09DFE8();
    func_0A2D00(&gRT_BackBuffer, 0);
    func_09F718(1);
    func_09F3C0(1, 1);
    func_09F2A0(1, 0, 1);
    func_09F8C8(1);
    func_09F808(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.active, 0x2A);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.active, 0, 0);
    for (column = 0; column < 8; column++) {
        func_0A2670(column * 64, 0, 64, 416, g_ENG_ClearColor, 0);
    }
}
