/* LEVEL_03.REL 0x0A2CA0. Isolated pinned link gives 904/896 bytes and 185
 * differing words from +0x0. Uploads a selected texture and emits its
 * register packet. Establish the packet's unwritten lanes and the original
 * zeroed scratch region before retrying the named memset and packet layout.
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

struct ImageInfo {
    char prefix[4];
    unsigned short format;
    unsigned short mode;
    unsigned short width;
    unsigned short height;
    unsigned short depth;
};

struct Image {
    char prefix[0x34];
    void *pixels;
    void *palette;
};

struct TextureLod {
    unsigned int fixed : 1;
    unsigned int reserved_1 : 1;
    unsigned int max_level : 3;
    unsigned int magnify : 1;
    unsigned int minify : 3;
    unsigned int address_mode : 1;
    unsigned int reserved_10 : 9;
    unsigned int level_scale : 2;
    unsigned int reserved_21 : 11;
    unsigned int bias : 12;
    unsigned int reserved_44 : 20;
};

struct TexturePacket {
    unsigned long tag;
    unsigned long tag_register;
    struct TextureLod tex1;
    unsigned long tex1_register;
    unsigned long tex0;
    unsigned long tex0_register;
    unsigned long mip1;
    unsigned long mip1_register;
    unsigned long mip2;
    unsigned long mip2_register;
};

extern unsigned char D_0020EF1C;
extern char D_002B9E88[];
extern int g_TEXMGR_LastTex;
extern unsigned int g_TextureMemory;
extern unsigned int g_PaletteMemory;

extern void image_upload__FP13DLIB_DISPLISTP10PS2Textureii(
    void *, struct Image *, unsigned int, unsigned int) __asm__("func_0A3AD0");
extern float logf(float);
extern int float_to_k__Ff(float) __asm__("func_0A3D58");
extern int func_0A0538(void *);
extern unsigned int get_psm_from_pixel_mode__Fi(int);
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

static __inline__ int ceil_log2(int value)
{
    int shift = 0;
    while ((1 << shift) < value)
        ++shift;
    return shift;
}

void func_0A2CA0(int id)
{
    unsigned int texture = id;
    struct DisplayList *list;
    struct Image *image;
    struct ImageInfo *info;
    struct TexturePacket packet;
    unsigned int texture_base;
    unsigned int palette_base;
    unsigned int format;
    int width;
    int height;
    int width_blocks;
    int lod;
    int tw;
    int th;
    unsigned long tex0;

    if (D_0020EF1C)
        texture |= 0x80000000u;
    if (texture == (unsigned int)g_TEXMGR_LastTex)
        return;

    list = *(struct DisplayList **)(db_dlist + 0x54);
    texture_base = g_TextureMemory;
    palette_base = g_PaletteMemory;
    image = (struct Image *)((unsigned int)D_002B9E88 + texture * 100u);
    close_empty_count(list);
    image_upload__FP13DLIB_DISPLISTP10PS2Textureii(list, image, texture_base,
                                                 palette_base);
    lod = float_to_k__Ff(-(logf(10000.0f) / 0.69314718055994530942f));
    info = (struct ImageInfo *)func_0A0538(image);
    width = info->width;
    height = info->height;
    if (width >= 33 && height >= 33) {
        int row_alignment = 256 / info->depth;
        unsigned int reduced_height = height - 1;

        reduced_height |= reduced_height >> 1;
        reduced_height |= reduced_height >> 2;
        reduced_height |= reduced_height >> 4;
        reduced_height |= reduced_height >> 8;
        reduced_height |= reduced_height >> 16;
        height = reduced_height + 1;
        width = (width + row_alignment - 1) & ~(row_alignment - 1);
    }
    format = get_psm_from_pixel_mode__Fi(info->depth);
    width_blocks = width / 64;
    if (width_blocks < 1)
        width_blocks = 1;

    packet.tag_register = 0x3f;
    packet.tex1_register = 0x14;
    packet.tex0_register = 6;
    packet.mip1_register = 0x34;
    packet.mip2_register = 0x36;
    th = ceil_log2(height);
    tw = ceil_log2(width);
    tex0 = palette_base | 0x02000000u;
    tex0 = (tex0 << 3) | 1;
    tex0 = (tex0 << 4) | th;
    tex0 = (tex0 << 4) | tw;
    tex0 = (tex0 << 6) | format;
    tex0 = (tex0 << 6) | width_blocks;
    packet.tex0 = (tex0 << 14) | texture_base;
    packet.tex1.fixed = 0;
    packet.tex1.max_level = 0;
    packet.tex1.magnify = 1;
    packet.tex1.minify = 5;
    packet.tex1.address_mode = 0;
    packet.tex1.level_scale = 0;
    packet.tex1.bias = lod;
    packet.tag = 1;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, &packet, 5);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);

    g_TEXMGR_LastTex = (int)texture;
}
