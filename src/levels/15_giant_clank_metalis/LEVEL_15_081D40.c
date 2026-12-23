/* RAC5 role
 * Symbol: func_081D40
 * Name: EndRenderFrame
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Loads the overlay matrix and default blend and texture state,
 *   clears the back buffer with a temporary height, and closes the current
 *   display list with an end tag. It sends the list, polls until the transfer
 *   is finished and resets the DMA after 1000 tries. It then swaps the frame
 *   buffers with the caller's flags, leaves the frame state, increments the
 *   frame counter and sets the default state for the next frame.
 * Evidence: SYSTEM_SwapFrame, dlib_displist_db_send_dma, sceDmaReset,
 *   g_bInFrame and gRT_BackBuffer are named imports. func_081920 is polled
 *   until it returns 0. The names of the state setters func_082D60,
 *   func_0828E8 and func_082E50 are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x081D40, LEVEL_21.REL + 0x081D40; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x081D40 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

typedef struct {
    char pad00[8];
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    int word[4];
} Tag;

typedef struct {
    int pad00;
    unsigned int *next;
    char *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

extern RenderTarget gRT_BackBuffer;
extern DisplayDouble db_dlist;
extern char g_GSSettings[];
extern unsigned char g_bInFrame;
extern int cur_MC;
extern int g_AspectRatioID;
extern Tag g_cntTag;
extern int D_0014B4C4;
extern char D_0014B3F0[];

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(void *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void List_SetBlendState(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void List_SetTexClamp(DisplayList *list, int u, int v) __asm__("dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1");
extern void List_DirectBegin(DisplayList *list) __asm__("dlib_displist_direct_begin__FP13DLIB_DISPLIST");
extern void List_AddData(DisplayList *list, unsigned long data, unsigned long address) __asm__("dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl");
extern void List_DirectEnd(DisplayList *list) __asm__("dlib_displist_direct_end__FP13DLIB_DISPLIST");
extern void List_Send(DisplayDouble *lists) __asm__("dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB");
extern void SwapFrame(void *settings, int frame, int a, int b, int wide, unsigned int c) __asm__("SYSTEM_SwapFrame__FP10GSSettingsiiibUi");
extern void FlushCache(int operation);
extern int DelayThread(int time);
extern int sceDmaReset(int mode);
extern void sceGsResetPath(void);
extern void func_0818C8(void);
extern int func_081920(int a, int b);
extern void func_0828E8(int a, int b, int c);
extern void func_082A08(int a, int b);
extern void func_082D60(int a);
extern void func_082E50(int a);
extern void func_082F10(int a);
extern void func_083538(void);
extern void func_086168(int flag);
extern void func_086318(void *target, int a);
extern void func_086590(void *target, int a);

static __inline__ void Close(DisplayList *list)
{
    unsigned int *next;

    *(Tag *)list->tag = g_cntTag;
    next = list->next;
    next[0] = 0;
    next[1] = 0;
    next[2] = 0;
    next[3] = 0x13000000;
    list->next += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = (char *)list->next;
    list->next += 4;
}

static __inline__ void End(DisplayList *list)
{
    u128 *out = (u128 *)list->tag;

    *out = qpack(0, 0, 0, 0xF0000000);
}

static __inline__ void Wait(void)
{
    unsigned int tries = 0;
    int busy;

    do {
        busy = func_081920(1, 0);
        tries++;
        DelayThread(80);
        if (tries >= 1000) {
            sceDmaReset(1);
            sceGsResetPath();
            busy = func_081920(0, 0);
        }
    } while (busy);
}

void func_081D40(unsigned int mode)
{
    unsigned short height;

    Gum_MatrixMode(5);
    Gum_LoadMatrix(D_0014B3F0);
    Gum_UpdateMatrix();
    func_082D60(0);
    func_0828E8(1, 0, 5);
    func_082F10(1);
    List_SetBlendState(db_dlist.list, 0x44);
    List_SetTexClamp(db_dlist.list, 1, 1);
    height = gRT_BackBuffer.height;
    gRT_BackBuffer.height = 0x200;
    func_086590(&gRT_BackBuffer, 1);
    gRT_BackBuffer.height = height;
    Close(db_dlist.list);
    Close(db_dlist.list);
    List_DirectBegin(db_dlist.list);
    List_AddData(db_dlist.list, 0, 0x61);
    List_DirectEnd(db_dlist.list);
    End(db_dlist.list);
    CpuSync();
    FlushCache(0);
    List_Send(&db_dlist);
    Wait();
    if (D_0014B4C4 != 0)
        func_0818C8();
    func_086168(0);
    SwapFrame(g_GSSettings, D_0014B4C4, 1, 1, g_AspectRatioID == 0, mode);
    g_bInFrame = 0;
    func_083538();
    cur_MC = -1;
    D_0014B4C4++;
    func_086318(&gRT_BackBuffer, 0);
    func_082D60(1);
    func_082A08(1, 1);
    func_0828E8(1, 0, 1);
    func_082F10(1);
    func_082E50(0);
}
