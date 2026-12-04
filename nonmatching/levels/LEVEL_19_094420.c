/*
 * pinned links 608/632 bytes, 79 different words, first byte +0x5.
 * Recover the original FRAME bit fields and reserved-bit treatment, plus tag
 * copy scheduling. Reconcile the four live GPRs at the 08F6F0 no-op and its
 * accepted void(void) declaration.
 */
/* Bind a render target, set its viewport, and optionally draw its setup rectangle. */
struct RenderTarget {
    unsigned int offset;
    unsigned int depth_offset;
    unsigned short width;
    unsigned short height;
    char pad0c[4];
    unsigned int format;
};

struct Quadword {
    unsigned int words[4];
};

struct DisplayList {
    unsigned int first;
    struct Quadword *write;
    struct Quadword *tag;
};

struct DisplayLists {
    char pad00[0x54];
    struct DisplayList *current;
};

struct FrameRegister {
    unsigned int base : 9;
    unsigned int reserved09 : 7;
    unsigned int width : 6;
    unsigned int reserved22 : 2;
    unsigned int format : 6;
    unsigned int reserved30 : 2;
    unsigned int write_mask;
    unsigned long register_index;
};

extern struct RenderTarget *g_pCurrentRenderTarget;
extern struct DisplayLists db_dlist;
extern struct Quadword g_cntTag;
extern void func_090DB8(void);
extern void func_0946F0(int, int);
extern void func_094740(int, int, int, int);
extern void func_08F510(unsigned short, unsigned short);
extern void func_08F6F0(int, int, int, int);
extern void func_08F460(int);
extern void func_08F4E0(unsigned char);
extern void func_090C00(int, int);
extern void func_090F58(int);
extern void func_093DC0(int, int, int, int, unsigned int, unsigned int);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(struct DisplayList *);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(struct DisplayList *);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(
    struct DisplayList *, const void *, int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(
    struct DisplayList *, unsigned long);

static __inline__ void start_packet(struct DisplayList *list)
{
    struct Quadword *word;

    *list->tag = g_cntTag;
    word = list->write;
    word->words[3] = 0x13000000;
    word->words[0] = 0;
    word->words[1] = 0;
    word->words[2] = 0;
    ++list->write;
    *(unsigned short *)list->tag = 1;
    list->tag = list->write++;
}

void func_094420(struct RenderTarget *target, unsigned int flags)
{
    struct FrameRegister frame;
    struct DisplayList *list;

    g_pCurrentRenderTarget = target;
    frame.base = target->offset >> 13;
    frame.width = target->width >> 6;
    frame.format = target->format;
    frame.register_index = 0x4c;
    frame.write_mask = 0;
    func_090DB8();

    list = db_dlist.current;
    start_packet(list);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, &frame, 1);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    start_packet(list);

    func_0946F0(2048 - (target->width >> 1), 2048 - (target->height >> 1));
    func_094740(2048, 2048, target->width, target->height);
    func_08F510(0xfff0, 16);
    func_08F6F0(0, 0, target->width, target->height);
    func_08F460(2);
    if (flags != 0) {
        func_08F4E0(0);
        func_090C00(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        func_090F58((flags & 4) != 0);
        func_093DC0(0, 0, (short)target->width, (short)target->height, 0xff000000, 0);
    }
}
