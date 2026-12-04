/* USA LEVEL_01.REL [0x0A1130, 0x0A1444).
 * sdk991111sync/gnu-ee-trial. Linked body 776 B, retail body 788 B.
 * 189 differing words, first difference +0x0.
 * -quiet -O2 -G0. 20 reviewed placements.
 * Recover the original display and frame state lifetimes under the qualified sync
 * profile. The frontend relative has the same normalized body and a similar frame
 * discrepancy.
 */
/* Adapted from the retained FRONTEND.REL body at 0x006850. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char reserved[8];
    u16 width;
    u16 height;
} RenderTarget;

extern RenderTarget gRT_BackBuffer;
extern char db_dlist[];
typedef struct {
    float elements[16];
} Matrix;

extern const Matrix D_001F6770;
extern char g_GSSettings[];
extern u32 g_ENG_ClearColor;
extern u8 g_bInFrame;
extern int cur_MC;
extern u32 D_0029F004;
extern int D_001F6840;

extern void func_0A0C78(void);
extern void func_0A0D68(void);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const Matrix *);
extern void func_0A2468(int);
extern void func_0A1FF0(int, int, int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(void *, unsigned long);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void func_0A53C0(short, short, short, short, u32, u32);
extern void func_0A5CC8(RenderTarget *, int);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(void *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(void *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(void *);
extern void FlushCache(int);
extern int func_0A1028(int, int);
extern void DelayThread(int);
extern void sceDmaReset(int);
extern void sceGsResetPath(void);
extern void func_0A0CC8(u32);
extern void func_0A58A0(int);
extern void SYSTEM_SwapFrame__FP10GSSettingsiiibUi(void *, int, int, int, int, u32);
extern void dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(void *);
extern void func_0A2C40(void);
extern void func_0A0D38(void);
extern void func_0A5A50(RenderTarget *, int);
extern void func_0A2110(int, int);
extern void func_0A2618(int);
extern void func_0A2558(int);

void func_0A1130(int unused, u32 frame_argument)
{
    RenderTarget *back = &gRT_BackBuffer;
    char *db = db_dlist;
    void *list;
    u16 saved_height;
    u32 timeout;
    int dma_busy;
    u32 column;

    func_0A0C78();
    func_0A0D68();
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&D_001F6770);
    func_0A2468(0);
    func_0A1FF0(1, 0, 5);
    list = *(void **)(db + 0x54);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    list = *(void **)(db + 0x54);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);

    func_0A53C0(0, 0, 1, (short)back->height, 0xff000000, 0);
    func_0A53C0((short)(back->width - 1), 0, 1,
                  (short)back->height, 0xff000000, 0);
    func_0A53C0(0, 0, (short)back->width, 1, 0xff000000, 0);
    func_0A53C0(0, (short)(back->height - 1),
                  (short)back->width, 1, 0xff000000, 0);

    saved_height = back->height;
    back->height = 0x200;
    func_0A5CC8(back, 1);
    back->height = saved_height;
    list = *(void **)(db + 0x54);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    list = *(void **)(db + 0x54);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0, 0x61);
    list = *(void **)(db + 0x54);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);

    __builtin_rac5_sync();
    timeout = 0;
    FlushCache(0);
    do {
        dma_busy = func_0A1028(1, 0);
        timeout++;
        DelayThread(0x50);
        if (timeout > 999) {
            sceDmaReset(1);
            sceGsResetPath();
            dma_busy = func_0A1028(0, 0);
        }
    } while (dma_busy != 0);

    func_0A0CC8(D_0029F004);
    func_0A58A0(0);
    SYSTEM_SwapFrame__FP10GSSettingsiiibUi(g_GSSettings, D_001F6840,
                                             1, 1, 0, frame_argument);
    list = *(void **)(db + 0x54);
    g_bInFrame = 0;
    D_0029F004 = (((u32 *)list)[1] - ((u32 *)list)[0]) & ~15u;
    dlib_displist_db_send_dma__FP16DLIB_DISPLIST_DB(db);
    func_0A2C40();
    cur_MC = -1;
    D_001F6840++;
    func_0A0D38();
    func_0A5A50(back, 0);
    func_0A2468(1);
    func_0A2110(1, 1);
    func_0A1FF0(1, 0, 1);
    func_0A2618(1);
    func_0A2558(0);
    list = *(void **)(db + 0x54);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x2a);
    list = *(void **)(db + 0x54);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    for (column = 0; column < 8; ++column) {
        func_0A53C0((short)(column * 64), 0, 0x40, 0x1a0,
                      g_ENG_ClearColor, 0);
    }
}
