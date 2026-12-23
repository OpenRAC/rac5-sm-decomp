/* RAC5 role
 * Symbol: func_006B68
 * Name: EndLoadingFrame
 * Kind: inferred
 * Subsystem: System / Frame end
 * Confidence: medium
 * Behavior: Finishes a frame outside the main loop. It resets matrices,
 *   depth, alpha and blend state, renders from the back buffer with a
 *   height of 512, closes the display list with two empty headers and an
 *   end tag, sends it, waits up to 1000 polls of 80 microseconds for the
 *   graphics hardware (then resets the DMA and the graphics path), calls
 *   func_0066F0 once a frame has been shown, swaps the frame with the mode
 *   that depends on the aspect ratio, counts the frame in D_0002B114 and
 *   restores the default state. The argument is the swap color.
 * Evidence: Same waiting loop and restore calls as FRONTEND:0x006850, whose
 *   boot twin is SYSTEM_EndFrame__FbUi; SYSTEM_SwapFrame, sceDmaReset,
 *   sceGsResetPath and g_AspectRatioID are named imports. Both callers lie
 *   in FRONTEND:0x000718; that it serves loading screens is a guess from
 *   its own frame counter.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x006B68; 1 USA placements
 */

/* USA FRONTEND.REL:0x006B68, 768 bytes, 1 placement; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Without the call of __builtin_rac5_sync, which this compiler does not have: compiled 756
 * bytes; 184 differing words by position, 44 after alignment; first difference +0x4. No
 * matching credit.
 * Remaining difference: the 128-bit end tag: retail packs it with nine instructions (dsll32
 * and or on one quadword register, blocker 16) and runs sync behind it. The register is
 * saved with sq, which moves the frame. Every other statement gives the retail code.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* FRONTEND:0x006B68 -- closes the display list of a frame, waits for the graphics hardware and swaps to the next frame. */
typedef struct {
    int unk0;
    int unk4;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    char bytes[16];
} Tag;

typedef struct {
    int unk0;
    unsigned int *write;
    Tag *tag;
} DisplayList;

typedef struct {
    char pad_00[0x54];
    DisplayList *active;
} DisplayListDb;

typedef struct GSSettings GSSettings;

typedef struct {
    float m[16];
} Matrix;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    unsigned int word[4];
} __attribute__((aligned(16))) QWdata;

extern RenderTarget gRT_BackBuffer;
extern DisplayListDb db_dlist;
extern Tag g_cntTag;
extern Matrix D_0002B050;
extern GSSettings g_GSSettings;
extern int g_AspectRatioID;
extern unsigned char g_bInFrame;
extern int cur_MC;
extern int D_0002B114;

extern void func_006120(int mode);
extern void func_006200(const Matrix *matrix);
extern void func_006320(void);
extern void func_007830(int enable);
extern void func_0073B8(int enable, int reference, int mode);
extern void func_0079E0(int enable);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *list, unsigned long state);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DisplayList *list, int u, int v);
extern void func_00A8C8(RenderTarget *target, int flag);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DisplayList *list, unsigned long value, unsigned long address);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *list);
extern void FlushCache(int operation);
extern void dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(DisplayListDb *db);
extern int func_006748(int mode, int timeout);
extern int DelayThread(int usec);
extern int sceDmaReset(int mode);
extern void sceGsResetPath(void);
extern void func_0066F0(void);
extern void func_00A5F0(int swap);
extern void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(GSSettings *settings, int frame, int a, int b, int mode, unsigned int color);
extern void func_007BF8(void);
extern void func_00A650(RenderTarget *target, int state);
extern void func_0074D8(int enable, int mode);
extern void func_007920(int enable);

static __inline__ void AddHeader(DisplayList *list)
{
    unsigned int *w;

    *list->tag = g_cntTag;
    w = list->write;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0x13000000;
    list->write = (unsigned int *)((char *)list->write + 0x10);
    *(unsigned short *)list->tag = 1;
    list->tag = (Tag *)list->write;
    list->write = (unsigned int *)((char *)list->write + 0x10);
}

void func_006B68(unsigned int color)
{
    unsigned short height;
    unsigned int count;
    int busy;
    u128 end;

    func_006120(5);
    func_006200(&D_0002B050);
    func_006320();
    func_007830(0);
    func_0073B8(1, 0, 5);
    func_0079E0(1);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(db_dlist.active, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.active, 1, 1);
    height = gRT_BackBuffer.height;
    gRT_BackBuffer.height = 512;
    func_00A8C8(&gRT_BackBuffer, 1);
    gRT_BackBuffer.height = height;
    AddHeader(db_dlist.active);
    AddHeader(db_dlist.active);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(db_dlist.active);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(db_dlist.active, 0, 0x61);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(db_dlist.active);
    end = 0xF0000000;
    *(u128 *)db_dlist.active->tag = end;
    __builtin_rac5_sync();
    FlushCache(0);
    dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(&db_dlist);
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
    if (D_0002B114 != 0)
        func_0066F0();
    func_00A5F0(0);
    SYSTEM_SwapFrame__FP10GSSettingsiiibUi(&g_GSSettings, D_0002B114, 1, 1, g_AspectRatioID == 0, color);
    g_bInFrame = 0;
    func_007BF8();
    cur_MC = -1;
    D_0002B114++;
    func_00A650(&gRT_BackBuffer, 0);
    func_007830(1);
    func_0074D8(1, 1);
    func_0073B8(1, 0, 1);
    func_0079E0(1);
    func_007920(0);
}
