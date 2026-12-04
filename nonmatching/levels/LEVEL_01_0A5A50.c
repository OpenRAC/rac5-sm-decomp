/* USA LEVEL_01.REL:0x0A5A50, 632-byte body.
 * Isolated pinned / gnu-ee-trial, -O2 -G0.
 * 632 of 632 bytes exact. Adapted from the boot RenderTo witness in
 * nonmatching/boot.
 * Reopen: Validate the same rendering roles and bindings at the other
 * module placements.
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

extern void func_0A22C8(void);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *dl, QWdata *data, int count);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *dl, unsigned long state);
extern void func_0A5D20(int, int);
extern void func_0A5D70(int, int, int, int);
extern void func_0A09B0(unsigned short lo, unsigned short hi);
extern void func_0A0B98(unsigned short, unsigned short, unsigned short, unsigned short);
extern void func_0A0908(int bit);
extern void func_0A0988(unsigned char v);
extern void func_0A2110(int enable, unsigned int mode);
extern void func_0A2468(int flag);
extern void func_0A53C0(short, short, short, short, unsigned int, unsigned int);

void func_0A5A50(RenderTarget *target, unsigned int flags) {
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
    func_0A22C8();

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

    func_0A5D20(0x800 - (target->width >> 1), 0x800 - (target->height >> 1));
    func_0A5D70(0x800, 0x800, target->width, target->height);
    func_0A09B0(0xFFF0, 0x10);
    func_0A0B98(0, 0, target->width, target->height);
    func_0A0908(2);
    if (flags) {
        func_0A0988(0);
        func_0A2110(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x44);
        if (flags & 4) {
            func_0A2468(1);
        } else {
            func_0A2468(0);
        }
        func_0A53C0(0, 0, target->width, target->height, 0xFF000000, 0);
    }
}
