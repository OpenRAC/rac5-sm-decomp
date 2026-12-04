/* LEVEL_10.REL:0x0A6B68.
 * The pinned route links all 632 body bytes here.
 * Placement binding of the retained boot VRAM_RenderTo routine.
 * Reopen for reviewed placement-local bindings and the complete module gate.
 */
/* Level binding of the USA retail render-target routine.
 * Based on nonmatching/boot/VRAM_RenderTo__FP12RenderTargetUi.c.
 */
typedef struct RenderTarget {
    unsigned int field00;
    unsigned int field04;
    unsigned short width;
    unsigned short height;
    unsigned short field0C;
    unsigned short field0E;
    unsigned int field10;
} RenderTarget;

typedef struct { unsigned int w[4]; } DLIB_GIFTAG;

typedef struct {
    char pad0[4];
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

typedef struct {
    char pad[0x54];
    DLIB_DISPLIST *pDlist;
} tDbDlist;

typedef struct {
    unsigned long fbp : 9;
    unsigned long pad09 : 7;
    unsigned long fbw : 6;
    unsigned long pad16 : 2;
    unsigned long psm : 6;
    unsigned long pad1E : 2;
    unsigned long fbmsk : 32;
    unsigned long addr;
} QWdata;

extern RenderTarget *g_pCurrentRenderTarget;
extern tDbDlist db_dlist;
extern DLIB_GIFTAG g_cntTag;

extern void func_0A33E0(void);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *dl, QWdata *data, int count);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *dl, unsigned long state);
extern void func_0A6E38(int, int);
extern void func_0A6E88(int, int, int, int);
extern void func_0A1AD0(unsigned short lo, unsigned short hi);
extern void func_0A1CB0(unsigned short, unsigned short, unsigned short, unsigned short);
extern void func_0A1A28(int bit);
extern void func_0A1AA8(unsigned char v);
extern void func_0A3228(int enable, unsigned int mode);
extern void func_0A3580(int flag);
extern void func_0A64D8(short, short, short, short, unsigned int, unsigned int);

void func_0A6B68(RenderTarget *target, unsigned int flags) {
    QWdata frame;
    DLIB_DISPLIST *dl;
    unsigned int *q;
    unsigned int *p;

    g_pCurrentRenderTarget = target;
    frame.fbp = *(unsigned int *)target >> 13;
    frame.fbw = target->width >> 6;
    frame.psm = target->field10;
    frame.fbmsk = 0;
    frame.addr = 0x4C;
    func_0A33E0();

    dl = db_dlist.pDlist;
    *(DLIB_GIFTAG *)dl->begin = g_cntTag;
    q = dl->cur;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0x13000000;
    dl->cur += 4;
    *(unsigned short *)dl->begin = 1;
    dl->begin = dl->cur;
    dl->cur += 4;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(dl);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(dl, &frame, 1);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(dl);

    *(DLIB_GIFTAG *)dl->begin = g_cntTag;
    p = dl->cur;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x13000000;
    dl->cur += 4;
    *(unsigned short *)dl->begin = 1;
    dl->begin = dl->cur;
    dl->cur += 4;

    func_0A6E38(0x800 - (target->width >> 1), 0x800 - (target->height >> 1));
    func_0A6E88(0x800, 0x800, target->width, target->height);
    func_0A1AD0(0xFFF0, 0x10);
    func_0A1CB0(0, 0, target->width, target->height);
    func_0A1A28(2);
    if (flags) {
        func_0A1AA8(0);
        func_0A3228(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x44);
        if (flags & 4) {
            func_0A3580(1);
        } else {
            func_0A3580(0);
        }
        func_0A64D8(0, 0, target->width, target->height, 0xFF000000, 0);
    }
}
