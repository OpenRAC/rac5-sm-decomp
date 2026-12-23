/* RAC5 role
 * Symbol: func_006850
 * Name: EndFrame
 * Kind: descriptive
 * Subsystem: System / Frame end
 * Confidence: high
 * Behavior: Finishes a frame. It ends the statistics, draws a one pixel
 *   black border and the final copy of the back buffer, closes the display
 *   list, waits up to 1000 polls of 80 microseconds for the graphics
 *   hardware (then resets the DMA and the graphics path), swaps the frame,
 *   records the display list size, sends the list, and restores the default
 *   depth, alpha, blend and clamp state before clearing the screen in eight
 *   64 pixel columns. The first argument is not read; the second is the
 *   swap color.
 * Evidence: Same call sequence as the named boot function
 *   SYSTEM_EndFrame__FbUi. func_006468, func_006558, func_0064B8 and
 *   func_006528 are the STAT functions, func_00A5F0, func_00A650 and
 *   func_00A8C8 the VRAM functions; SYSTEM_SwapFrame, sceDmaReset and
 *   sceGsResetPath are named imports.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x006850; 1 USA placements
 */

/* USA FRONTEND.REL:0x006850, 788 bytes, 1 placement; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Without the call of __builtin_rac5_sync, which this compiler does not have: compiled 780
 * bytes; 187 differing words by position, 64 after alignment; first difference +0x4. No
 * matching credit.
 * Remaining difference: retail runs sync before the FlushCache call. The SN compiler has no
 * builtin for it, and without it the code around it is scheduled in another order; with a
 * stand-in that emits sync every other word is equal. sdk991111sync has a builtin, but
 * gives another stack frame. The boot function SYSTEM_EndFrame__FbUi has the same body.
 * Reopen when the prodg2953 route has an accepted way to emit sync.
 */
/* FRONTEND:0x006850 -- finishes the display list of a frame, waits for the graphics hardware and prepares the next frame. */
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
extern Matrix D_0002B050;
extern GSSettings g_GSSettings;
extern unsigned int g_ENG_ClearColor;
extern unsigned char g_bInFrame;
extern int cur_MC;
extern int D_0010EC84;
extern int D_0002B110;

extern void func_006468(void);
extern void func_006558(void);
extern void func_006120(int mode);
extern void func_006200(const Matrix *matrix);
extern void func_007830(int enable);
extern void func_0073B8(int enable, int reference, int mode);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *list, unsigned long state);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int u, int v);
extern void func_00A150(short x, short y, short width, short height, unsigned int color, unsigned int depth);
extern void func_00A8C8(RenderTarget *target, int flag);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *list, unsigned long value, unsigned long address);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *list);
extern void FlushCache(int operation);
extern int func_006748(int mode, int timeout);
extern int DelayThread(int usec);
extern int sceDmaReset(int mode);
extern void sceGsResetPath(void);
extern void func_0064B8(unsigned int bytes);
extern void func_00A5F0(int swap);
extern void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(GSSettings *settings, int frame, int a, int b, int mode, unsigned int color);
extern void dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(DisplayListDb *db);
extern void func_007BF8(void);
extern void func_006528(void);
extern void func_00A650(RenderTarget *target, int state);
extern void func_0074D8(int enable, int mode);
extern void func_0079E0(int enable);
extern void func_007920(int enable);

void func_006850(int mode, unsigned int color)
{
    unsigned short height;
    unsigned int count;
    unsigned int column;
    int busy;

    func_006468();
    func_006558();
    func_006120(5);
    func_006200(&D_0002B050);
    func_007830(0);
    func_0073B8(1, 0, 5);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.active, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.active, 1, 1);
    func_00A150(0, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    func_00A150(gRT_BackBuffer.width - 1, 0, 1, gRT_BackBuffer.height, 0xFF000000, 0);
    func_00A150(0, 0, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    func_00A150(0, gRT_BackBuffer.height - 1, gRT_BackBuffer.width, 1, 0xFF000000, 0);
    height = gRT_BackBuffer.height;
    gRT_BackBuffer.height = 512;
    func_00A8C8(&gRT_BackBuffer, 1);
    gRT_BackBuffer.height = height;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(db_dlist.active);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(db_dlist.active, 0, 0x61);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(db_dlist.active);
    __builtin_rac5_sync();
    FlushCache(0);
    count = 0;
    do {
        busy = func_006748(1, 0);
        count++;
        DelayThread(80);
        if (count >= 1000) {
            sceDmaReset(1);
            sceGsResetPath();
            busy = func_006748(0, 0);
        }
    } while (busy != 0);
    func_0064B8(D_0010EC84);
    func_00A5F0(0);
    SYSTEM_SwapFrame__FP10GSSettingsiiibUi(&g_GSSettings, D_0002B110, 1, 1, 0, color);
    D_0010EC84 = ((db_dlist.active->cur - db_dlist.active->start) >> 4) * 16;
    g_bInFrame = 0;
    dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(&db_dlist);
    func_007BF8();
    cur_MC = -1;
    D_0002B110++;
    func_006528();
    func_00A650(&gRT_BackBuffer, 0);
    func_007830(1);
    func_0074D8(1, 1);
    func_0073B8(1, 0, 1);
    func_0079E0(1);
    func_007920(0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.active, 0x2A);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.active, 0, 0);
    for (column = 0; column < 8; column++) {
        func_00A150(column * 64, 0, 64, 416, g_ENG_ClearColor, 0);
    }
}
