/* USA LEVEL_24.REL at 0x09F2C8. Observed body 632 bytes.
 * Adapted from nonmatching/boot/VRAM_RenderTo__FP12RenderTargetUi.c.
 * Pinned GNU EE -O2 -G0 reproduces all 632 bytes and four named imports.
 * The original call to the local scissor stub carries four arguments.
 * Reconcile the accepted no-argument stub definition and review the local
 * drawing and display-list contracts before integration.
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

extern void func_09BB40(void);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *dl, QWdata *data, int count);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *dl, unsigned long state);
extern void func_09F598(int, int);
extern void func_09F5E8(int, int, int, int);
extern void func_09A230(unsigned short lo, unsigned short hi);
extern void func_09A410(unsigned short, unsigned short, unsigned short, unsigned short);
extern void func_09A188(int bit);
extern void func_09A208(int value);
extern void func_09B988(int enable, int mode);
extern void func_09BCE0(int flag);
extern void func_09EC38(short, short, short, short, unsigned int, unsigned int);

void func_09F2C8(RenderTarget *target, unsigned int flags) {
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
    func_09BB40();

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

    func_09F598(0x800 - (target->width >> 1), 0x800 - (target->height >> 1));
    func_09F5E8(0x800, 0x800, target->width, target->height);
    func_09A230(0xFFF0, 0x10);
    func_09A410(0, 0, target->width, target->height);
    func_09A188(2);
    if (flags) {
        func_09A208(0);
        func_09B988(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x44);
        if (flags & 4) {
            func_09BCE0(1);
        } else {
            func_09BCE0(0);
        }
        func_09EC38(0, 0, target->width, target->height, 0xFF000000, 0);
    }
}
