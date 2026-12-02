/* LEVEL_05.REL 0x0A4010, 632-byte body.
 * Binds the render target, writes the FRAME register, sets the viewport, and optionally clears with the selected depth-write flag.
 * The pinned route links 632 of 632 bytes, with 47 differing words from +0x4.
 * Recover the entry scheduling of the current-target store and reconcile the four live arguments to the shared no-op placement.
 */
typedef unsigned int u32;
typedef unsigned long u64;

typedef union {
    u32 word[4];
    unsigned short count;
} GifTag;

typedef struct {
    int pad00;
    u32 *next;
    GifTag *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *current;
} DisplayLists;

typedef struct {
    u32 frame_base;
    u32 depth_base;
    unsigned short width;
    unsigned short height;
    char pad0c[4];
    u32 pixel_format;
} RenderTarget;

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef union {
    struct {
        u32 base : 9;
        u32 reserved09 : 7;
        u32 buffer_width : 6;
        u32 reserved22 : 2;
        u32 pixel_format : 6;
        u32 reserved30 : 2;
        u32 write_mask;
        u64 register_id;
    } frame;
    Quadword data;
} RegisterWrite;

extern DisplayLists db_dlist;
extern GifTag g_cntTag;
extern RenderTarget *g_pCurrentRenderTarget;
extern void SYSTEM_RefreshTestAndZStates__Fv(void) __asm__("func_0A0888");
extern void func_0A42E0(int, int);
extern void VRAM_SetViewport__Fiiii(int, int, int, int) __asm__("func_0A4330");
extern void func_09EF68(unsigned short, unsigned short);
extern void func_09F150(int, int, int, int);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int) __asm__("func_09EEC0");
extern void func_09EF40(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, int) __asm__("func_0A06D0");
extern void SYSTEM_SetDepthWrite__Fb(int) __asm__("func_0A0A28");
extern void func_0A3980(int, int, short, short, u32, u64);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(
    DisplayList *, Quadword *, int);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *, u64);

static __inline__ void add_count_tag(DisplayList *list)
{
    u32 *header;

    *list->tag = g_cntTag;
    header = list->next;
    header[3] = 0x13000000;
    header[0] = 0;
    header[1] = 0;
    header[2] = 0;
    list->next += 4;
    list->tag->count = 1;
    list->tag = (GifTag *)list->next;
    list->next += 4;
}

void func_0A4010(RenderTarget *target, u32 flags)
{
    RegisterWrite frame;
    DisplayList *list;

    g_pCurrentRenderTarget = target;
    frame.frame.base = target->frame_base >> 13;
    frame.frame.buffer_width = target->width >> 6;
    frame.frame.pixel_format = target->pixel_format;
    frame.frame.register_id = 0x4c;
    frame.frame.write_mask = 0;
    SYSTEM_RefreshTestAndZStates__Fv();

    list = db_dlist.current;
    add_count_tag(list);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, &frame.data, 1);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    add_count_tag(list);
    func_0A42E0(2048 - (target->width >> 1), 2048 - (target->height >> 1));
    VRAM_SetViewport__Fiiii(2048, 2048, target->width, target->height);
    func_09EF68(65520, 16);
    func_09F150(0, 0, target->width, target->height);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(2);

    if (flags) {
        func_09EF40(0);
        SYSTEM_SetDepthTestMode__FbUi(1, 1);
        dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
        if (flags & 4)
            SYSTEM_SetDepthWrite__Fb(1);
        else
            SYSTEM_SetDepthWrite__Fb(0);
        func_0A3980(0, 0, (short)target->width, (short)target->height, 0xff000000, 0);
    }
}
