/* USA FRONTEND.REL:0x00A650, 632-byte VRAM_RenderTo body.
 * Adapted from the boot witness in nonmatching/boot. The default pinned
 * compiler and GNU assembler (-O2 -G0) link all 632 bytes in FRONTEND.
 * The numbered levels have the same body with different local call targets.
 * Reopen after reviewing placement-local bindings and the Scissor stub ABI.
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

extern void func_007690(void);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *dl, QWdata *data, int count);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *dl, unsigned long state);
extern void func_00A908(int, int);
extern void func_00A928(int, int, int, int);
extern void func_005E30(unsigned short lo, unsigned short hi);
extern void func_005EE0(unsigned short, unsigned short, unsigned short, unsigned short);
extern void func_005D98(int bit);
extern void func_005E08(unsigned char v);
extern void func_0074D8(int enable, int mode);
extern void func_007830(int flag);
extern void func_00A150(short, short, short, short, unsigned int, unsigned int);

void func_00A650(RenderTarget *target, unsigned int flags) {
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
    func_007690();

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

    func_00A908(0x800 - (target->width >> 1), 0x800 - (target->height >> 1));
    func_00A928(0x800, 0x800, target->width, target->height);
    func_005E30(0xFFF0, 0x10);
    func_005EE0(0, 0, target->width, target->height);
    func_005D98(2);
    if (flags) {
        func_005E08(0);
        func_0074D8(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x44);
        if (flags & 4) {
            func_007830(1);
        } else {
            func_007830(0);
        }
        func_00A150(0, 0, target->width, target->height, 0xFF000000, 0);
    }
}
