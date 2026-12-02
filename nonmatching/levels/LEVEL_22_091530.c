/* USA LEVEL_22.REL at 0x091530. Observed body 896 bytes.
 * Reconstruction of the texture selection and its register packet.
 * The retail path keeps stack residue in its mipmap register payloads.
 * An additional 24-byte clear follows the five submitted quadwords.
 * The retained form represents the known packet fields. The original
 * storage for the clear and its relationship to the payload need review.
 * Pinned GNU EE -O2 -G0 uses an explicit zero-divisor case and differs
 * in frame and instruction order. Reopen after recovering the storage
 * contract and checking the six named import relocations.
 * Isolated link 908/896 bytes, first difference at +0x0.
 */
struct Quadword {
    unsigned long value;
    unsigned long reg;
};

struct GifTag {
    unsigned int words[4];
};

struct DisplayList {
    char pad[4];
    unsigned int *cursor;
    unsigned int *begin;
};

struct DisplayLists {
    char pad[0x54];
    struct DisplayList *active;
};

struct Image {
    unsigned char record[0x64];
};

struct ImageInfo {
    char pad[8];
    unsigned short width;
    unsigned short height;
    unsigned short depth;
};

struct TexFilter {
    unsigned long lcm : 1;
    unsigned long : 1;
    unsigned long max_level : 3;
    unsigned long mag : 1;
    unsigned long min : 3;
    unsigned long auto_base : 1;
    unsigned long : 9;
    unsigned long level : 2;
    unsigned long : 11;
    unsigned long bias : 12;
    unsigned long : 20;
};

union TexturePacket {
    struct Quadword registers[5];
    struct {
        struct Quadword flush;
        struct TexFilter filter;
    } fields;
};

extern unsigned char D_00155C1C;
extern struct Image D_001F4BC8[];
extern unsigned int g_TEXMGR_LastTex;
extern unsigned int g_TextureMemory;
extern unsigned int g_PaletteMemory;
extern struct GifTag g_cntTag;
extern struct DisplayLists db_dlist;

extern void func_092360(struct DisplayList *, struct Image *, unsigned int, unsigned int);
extern int func_08EE30(void *);
extern int func_0925E8(float);
extern unsigned int get_psm_from_pixel_mode__Fi(int);
extern float logf(float);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(struct DisplayList *);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(struct DisplayList *);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(
    struct DisplayList *, struct Quadword *, int);

void func_091530(unsigned int texture_id)
{
    struct DisplayList *list;
    unsigned int *cursor;
    struct Image *image;
    struct ImageInfo *info;
    union TexturePacket packet;
    unsigned int texture_memory;
    unsigned int palette_memory;
    unsigned int height;
    unsigned int width;
    unsigned int blocks;
    unsigned int pixel_mode;
    unsigned int width_log;
    unsigned int height_log;
    int bias;

    if (D_00155C1C)
        texture_id |= 0x80000000U;
    if (g_TEXMGR_LastTex == texture_id)
        return;

    list = db_dlist.active;
    texture_memory = g_TextureMemory;
    palette_memory = g_PaletteMemory;
    image = (struct Image *)((char *)D_001F4BC8 + texture_id * sizeof(*image));
    *(struct GifTag *)list->begin = g_cntTag;
    cursor = list->cursor;
    cursor[3] = 0x13000000;
    cursor[0] = 0;
    cursor[1] = 0;
    cursor[2] = 0;
    list->cursor += 4;
    *(unsigned short *)list->begin = 1;
    list->begin = list->cursor;
    list->cursor += 4;

    func_092360(list, image, texture_memory, palette_memory);
    bias = func_0925E8(-(logf(10000.0f) / 0.6931472f));
    info = (struct ImageInfo *)(unsigned int)func_08EE30(image);
    width = info->width;
    height = info->height;
    if (width > 32 && height > 32) {
        int depth = info->depth;
        unsigned int align = (depth != 0 ? 256 / depth : -1) - 1;
        height--;
        height |= height >> 1;
        height |= height >> 2;
        height |= height >> 4;
        height |= height >> 8;
        height |= height >> 16;
        height++;
        width = (width + align) & ~align;
    }
    pixel_mode = get_psm_from_pixel_mode__Fi(info->depth);

    blocks = width / 64;
    if (blocks == 0)
        blocks = 1;
    packet.registers[0].reg = 0x3f;
    packet.registers[1].reg = 0x14;
    packet.registers[2].reg = 6;
    packet.registers[3].reg = 0x34;
    packet.registers[4].reg = 0x36;
    for (height_log = 0; (1U << height_log) < height; height_log++)
        ;
    for (width_log = 0; (1U << width_log) < width; width_log++)
        ;

    packet.fields.filter.lcm = 0;
    packet.fields.filter.max_level = 0;
    packet.fields.filter.mag = 1;
    packet.fields.filter.min = 5;
    packet.fields.filter.auto_base = 0;
    packet.fields.filter.level = 0;
    packet.fields.filter.bias = bias;
    packet.registers[2].value =
        ((((((((unsigned long)(palette_memory | 0x02000000U) << 3) | 1)
              << 4 | height_log) << 4 | width_log) << 6 | pixel_mode)
              << 6 | blocks) << 14) | texture_memory;
    packet.registers[0].value = 1;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, packet.registers, 5);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    g_TEXMGR_LastTex = texture_id;
}
