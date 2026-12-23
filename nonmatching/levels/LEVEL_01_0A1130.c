/* RAC5 role
 * Symbol: func_0A1130
 * Name: SYSTEM_EndFrame
 * Kind: inferred
 * Subsystem: Rendering / Frame control
 * Confidence: high
 * Behavior: Ends the frame in progress. It resets the matrix and the depth
 *   state, draws a one-pixel black border around the back buffer, renders
 *   to the buffer with a height of 512 lines and closes the display list.
 *   It then waits until the graphics hardware is idle and resets it after a
 *   thousand tries, swaps the frame, sends the finished list and opens the
 *   next frame with a cleared back buffer drawn in eight columns.
 * Evidence: The named imports SYSTEM_SwapFrame, FlushCache, sceDmaReset and
 *   sceGsResetPath and the globals db_dlist, gRT_BackBuffer,
 *   g_ENG_ClearColor and g_bInFrame show the steps. The body has the same
 *   source shape as the boot function SYSTEM_EndFrame(bool, unsigned int);
 *   the first argument is not used.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A1130; 20 USA placements
 */

/* USA LEVEL_01.REL:0x0A1130, 788 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Without the call of __builtin_rac5_sync, which this compiler does not have: compiled 780
 * bytes; 187 differing words by position, 64 after alignment; first difference +0x4. No
 * matching credit.
 * Remaining difference: retail runs sync before the FlushCache call. The SN compiler has no
 * builtin for it, and without it the code around it is scheduled in another order; with a
 * stand-in that emits sync every other word is equal. sdk991111sync has a builtin, but
 * gives another stack frame.
 * Reopen when the prodg2953 route has an accepted way to emit sync.
 */
/* LEVEL_01:0x0A1130 -- finishes the display list of a frame, waits for the graphics hardware and prepares the next frame. */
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
extern Matrix D_001F6770;
extern GSSettings g_GSSettings;
extern unsigned int g_ENG_ClearColor;
extern unsigned char g_bInFrame;
extern int cur_MC;
extern int D_0029F004;
extern int D_001F6840;

extern void func_0A0C78(void);
extern void func_0A0D68(void);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(const Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void func_0A2468(int enable);
extern void func_0A1FF0(int enable, int reference, int mode);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *list, unsigned long state);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int u, int v);
extern void func_0A53C0(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_0A5CC8(RenderTarget *target, int flag);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *list, unsigned long value, unsigned long address);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *list);
extern void FlushCache(int operation);
extern int func_0A1028(int mode, int timeout);
extern int DelayThread(int usec);
extern int sceDmaReset(int mode);
extern void sceGsResetPath(void);
extern void func_0A0CC8(unsigned int bytes);
extern void func_0A58A0(int swap);
extern void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(GSSettings *settings, int frame, int a, int b, int mode, unsigned int color);
extern void dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(DisplayListDb *db);
extern void func_0A2C40(void);
extern void func_0A0D38(void);
extern void func_0A5A50(RenderTarget *target, int state);
extern void func_0A2110(int enable, int mode);
extern void func_0A2618(int enable);
extern void func_0A2558(int enable);

void func_0A1130(int mode, unsigned int color)
{
    unsigned short height;
    unsigned int count;
    unsigned int column;
    int busy;

    func_0A0C78();
    func_0A0D68();
    Gum_MatrixMode(5);
    Gum_LoadMatrix(&D_001F6770);
    func_0A2468(0);
    func_0A1FF0(1, 0, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.active, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.active, 1, 1);
    func_0A53C0(0, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    func_0A53C0(gRT_BackBuffer.width - 1, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    func_0A53C0(0, 0, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    func_0A53C0(0, gRT_BackBuffer.height - 1, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    height = gRT_BackBuffer.height;
    gRT_BackBuffer.height = 512;
    func_0A5CC8(&gRT_BackBuffer, 1);
    gRT_BackBuffer.height = height;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(db_dlist.active);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(db_dlist.active, 0, 0x61);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(db_dlist.active);
    __builtin_rac5_sync();
    FlushCache(0);
    count = 0;
    do {
        busy = func_0A1028(1, 0);
        count++;
        DelayThread(80);
        if (count >= 1000) {
            sceDmaReset(1);
            sceGsResetPath();
            busy = func_0A1028(0, 0);
        }
    } while (busy != 0);
    func_0A0CC8(D_0029F004);
    func_0A58A0(0);
    SYSTEM_SwapFrame__FP10GSSettingsiiibUi(&g_GSSettings, D_001F6840, 1, 1, 0, color);
    D_0029F004 = ((db_dlist.active->cur - db_dlist.active->start) >> 4) * 16;
    g_bInFrame = 0;
    dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(&db_dlist);
    func_0A2C40();
    cur_MC = -1;
    D_001F6840++;
    func_0A0D38();
    func_0A5A50(&gRT_BackBuffer, 0);
    func_0A2468(1);
    func_0A2110(1, 1);
    func_0A1FF0(1, 0, 1);
    func_0A2618(1);
    func_0A2558(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.active, 0x2A);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.active, 0, 0);
    for (column = 0; column < 8; column++) {
        func_0A53C0(column * 64, 0, 64, 416, g_ENG_ClearColor, 0);
    }
}
