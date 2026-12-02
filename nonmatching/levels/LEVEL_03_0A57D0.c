/* LEVEL_03.REL 0x0A57D0. Isolated pinned link gives 620/632 bytes and 88
 * differing words from +0x4. Render target setup emits the frame register
 * and initializes viewport and clear state. Recover the packet field
 * construction and reconcile the live arguments at the viewport stub before
 * comparing the named calls at their original offsets.
 */
struct DisplayTag {
    unsigned int words[4];
};

struct DisplayList {
    unsigned int prefix;
    unsigned int *cursor;
    struct DisplayTag *tag;
};

extern char db_dlist[];
extern struct DisplayTag g_cntTag[];

struct RenderTarget {
    unsigned int color_address;
    unsigned int depth_address;
    unsigned short width;
    unsigned short height;
    char prefix[4];
    unsigned int pixel_mode;
};

struct FrameWrite {
    unsigned int base : 9;
    unsigned int reserved_9 : 7;
    unsigned int width : 6;
    unsigned int reserved_22 : 2;
    unsigned int format : 6;
    unsigned int reserved_30 : 2;
    unsigned int write_mask;
    unsigned long register_id;
};

extern struct RenderTarget *g_pCurrentRenderTarget;

extern void func_0A2048(void);
extern void func_0A5AA0(int, int);
extern void func_0A5AF0(int, int, int, int);
extern void func_0A0738(unsigned short, unsigned short);
extern void func_0A0918(void);
extern void func_0A0690(int);
extern void func_0A0710(int);
extern void func_0A1E90(int, int);
extern void func_0A21E8(int);
extern void func_0A5140(unsigned short, unsigned short, short, short,
                        unsigned int, unsigned int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(
    void *, unsigned long);

extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(void *);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(
    void *, void *, int);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(void *);

static __inline__ void close_empty_count(struct DisplayList *list)
{
    unsigned int *cursor;

    *list->tag = g_cntTag[0];
    cursor = list->cursor;
    cursor[3] = 0x13000000;
    cursor[0] = 0;
    cursor[1] = 0;
    cursor[2] = 0;
    list->cursor += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = (struct DisplayTag *)list->cursor;
    list->cursor += 4;
}

void func_0A57D0(struct RenderTarget *target, unsigned int clear_flags)
{
    struct FrameWrite frame;
    struct DisplayList *list;

    g_pCurrentRenderTarget = target;
    frame.base = target->color_address >> 13;
    frame.width = target->width >> 6;
    frame.format = target->pixel_mode;
    frame.register_id = 0x4c;
    frame.write_mask = 0;

    func_0A2048();
    list = *(struct DisplayList **)(db_dlist + 0x54);
    close_empty_count(list);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, &frame, 1);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    close_empty_count(list);

    func_0A5AA0(2048 - (target->width >> 1), 2048 - (target->height >> 1));
    func_0A5AF0(2048, 2048, target->width, target->height);
    func_0A0738(0xfff0, 16);
    func_0A0918();
    func_0A0690(2);

    if (clear_flags != 0) {
        func_0A0710(0);
        func_0A1E90(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        if (clear_flags & 4)
            func_0A21E8(1);
        else
            func_0A21E8(0);
        func_0A5140(0, 0, target->width, target->height, 0xff000000u, 0);
    }
}
