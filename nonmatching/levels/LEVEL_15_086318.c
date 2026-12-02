/* USA LEVEL_15.REL:0x086318.
 * pinned/gnu-ee-trial, 632/632 linked bytes, exact in the local link.
 * Exact isolated render-target body on LEVEL_15 and the read-only LEVEL_21
 * copy. Review address-local call bindings for the other named twins
 * before integration.
 */
/* Placement adaptation of the retained boot VRAM_RenderTo C. */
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

extern void func_082BC0(void);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *dl, QWdata *data, int count);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *dl);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *dl, unsigned long state);
extern void func_0865E8(int, int);
extern void func_086638(int, int, int, int);
extern void func_081318(unsigned short lo, unsigned short hi);
extern void func_0814F8(unsigned short, unsigned short, unsigned short, unsigned short);
extern void func_081270(int bit);
extern void func_0812F0(unsigned char v);
extern void func_082A08(int enable, unsigned int mode);
extern void func_082D60(int flag);
extern void func_085CB8(short, short, short, short, unsigned int, unsigned int);

void func_086318(RenderTarget *target, unsigned int flags) {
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
    func_082BC0();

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

    func_0865E8(0x800 - (target->width >> 1), 0x800 - (target->height >> 1));
    func_086638(0x800, 0x800, target->width, target->height);
    func_081318(0xFFF0, 0x10);
    func_0814F8(0, 0, target->width, target->height);
    func_081270(2);
    if (flags) {
        func_0812F0(0);
        func_082A08(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(dl, 0x44);
        if (flags & 4) {
            func_082D60(1);
        } else {
            func_082D60(0);
        }
        func_085CB8(0, 0, target->width, target->height, 0xFF000000, 0);
    }
}
