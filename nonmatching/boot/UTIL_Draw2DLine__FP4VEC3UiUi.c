/* USA boot 0x01E8B8E8. Emit the four-vertex line packet.
 * gnu-ee-trial with pinned. 1016/1288 linked bytes.
 * First differing word at +0x4. Recover the local GIF tag aggregate and the display-list cursor updates with the initialization call sequence fixed.
 */
typedef struct {
    unsigned int words[4];
} PacketWords;

typedef struct {
    int unknown_00;
    unsigned int *cursor;
    unsigned int *tag;
} DLIB_DISPLIST;

extern PacketWords g_cntTag;


typedef struct {
    char unknown_00[0x54];
    DLIB_DISPLIST *list;
} DisplayListDatabase;

typedef union {
    PacketWords packet;
    unsigned long halves[2];
} GifTag;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern DisplayListDatabase db_dlist;
extern unsigned int *D_01F7794C;
extern void SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int);

static inline unsigned int *write_vif_quadword(unsigned int *cursor,
                                               unsigned int first, unsigned int last)
{
    cursor[0] = first;
    cursor[1] = 0;
    cursor[2] = 0;
    cursor[3] = last;
    D_01F7794C = cursor + 4;
    return cursor + 4;
}

static inline unsigned int *align_quadword(unsigned int *cursor)
{
    while ((unsigned int)cursor & 15)
        *cursor++ = 0;
    D_01F7794C = cursor;
    return cursor;
}

static inline void finish_packet(DLIB_DISPLIST *list, unsigned int *cursor)
{
    list->cursor = cursor;
    *(unsigned short *)list->tag = (((char *)list->cursor - (char *)list->tag) >> 4) - 1;
    list->tag = list->cursor;
    list->cursor += 4;
}

extern unsigned char g_bTryAntialias;
extern void dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(
    DLIB_DISPLIST *, int, unsigned long, unsigned long, unsigned long, unsigned long);

void UTIL_Draw2DLine__FP4VEC3UiUi(VEC3 *vertices, unsigned int color, unsigned int depth)
{
    unsigned long aa = 0;
    unsigned long blend = 1;
    GifTag tag;
    unsigned int *cursor;
    VEC3 *positions;
    DLIB_DISPLIST *list;
    unsigned int i;

    dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(
        db_dlist.list, 1, 0, 1, 0x44, 0x7F00000000UL);
    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0);
    if (g_bTryAntialias && (color & 0xFF000000U) == 0xFF000000U) {
        aa = 1;
        blend = 0;
    }
    tag.halves[0] = 4 | 0x8000UL | (1UL << 46)
        | ((9UL | (blend << 6) | (aa << 7) | 0x100) << 47) | (3UL << 60);
    tag.halves[1] = 0x413;

    list = db_dlist.list;
    *(PacketWords *)list->tag = g_cntTag;
    cursor = list->cursor;
    D_01F7794C = cursor;
    cursor = write_vif_quadword(cursor, 0x01000404, 0x6C018000);
    *(PacketWords *)cursor = tag.packet;
    cursor += 4;
    D_01F7794C = cursor;
    cursor = write_vif_quadword(cursor, 0x01000103, 0x6E048002);
    color = ((color >> 1) & 0x7F000000U) | (color & 0x00FFFFFF);
    for (i = 0; i < 4; ++i)
        *cursor++ = color;

    cursor = align_quadword(cursor);
    cursor = write_vif_quadword(cursor, 0, 0x68048003);
    positions = (VEC3 *)cursor;
    positions[0].x = vertices[0].x;
    positions[0].y = vertices[0].y;
    positions[0].z = depth;
    positions[1].x = vertices[1].x;
    positions[1].y = vertices[1].y;
    positions[1].z = depth;
    positions[2].x = vertices[0].x;
    positions[2].y = vertices[0].y;
    positions[2].z = depth;
    positions[3].x = vertices[0].x;
    positions[3].y = vertices[0].y;
    positions[3].z = depth;
    cursor = align_quadword((unsigned int *)(positions + 4));

    cursor = write_vif_quadword(cursor, 0x01000404, 0x17000000);
    finish_packet(db_dlist.list, cursor);
}
