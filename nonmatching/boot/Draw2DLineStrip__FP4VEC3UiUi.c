/* USA boot 0x01E859E8. Emit a strip of 2D vertices with a fixed depth.
 * gnu-ee-trial with pinned. 896/1168 linked bytes.
 * First differing word at +0x0. Recover the four-aligned GIF tag aggregate and cursor liveness within the inline display-list helpers.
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

static inline void start_packet(DLIB_DISPLIST *list)
{
    unsigned int *header;

    *(PacketWords *)list->tag = g_cntTag;
    header = list->cursor;
    header[3] = 0x13000000;
    header[0] = 0;
    header[1] = 0;
    header[2] = 0;
    list->cursor += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = list->cursor;
    list->cursor += 4;
}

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

typedef struct {
    float x;
    float y;
    float z;
    float w;
} StripVertex;

void Draw2DLineStrip__FP4VEC3UiUi(VEC3 *vertices, unsigned int count, unsigned int color)
{
    GifTag tag;
    unsigned int *cursor;
    StripVertex *position;
    unsigned int i;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0);
    start_packet(db_dlist.list);

    color = ((color >> 1) & 0x7F000000U) | (color & 0x00FFFFFF);
    tag.halves[0] = ((count - 1) & 0x7FFF) | 0x8000UL | (1UL << 46) | (0x14AUL << 47) | (3UL << 60);
    tag.halves[1] = 0x413;
    *(PacketWords *)db_dlist.list->tag = g_cntTag;
    cursor = db_dlist.list->cursor;
    D_01F7794C = cursor;
    cursor = write_vif_quadword(cursor, 0x01000404, 0x6C018000);
    *(PacketWords *)cursor = tag.packet;
    cursor += 4;
    D_01F7794C = cursor;
    cursor = write_vif_quadword(cursor, 0x01000103, (count << 16) | 0x6E008002);
    for (i = 0; i < count; ++i)
        *cursor++ = color;

    D_01F7794C = cursor;
    cursor = write_vif_quadword(cursor, 0, (count << 16) | 0x6C008003);
    position = (StripVertex *)cursor;
    for (i = 0; i < count; ++i) {
        position[i].x = vertices[i].x;
        position[i].y = vertices[i].y;
        position[i].z = 16777215.0f;
        position[i].w = 1.0f;
    }
    cursor = align_quadword((unsigned int *)(position + count));
    cursor = write_vif_quadword(cursor, 0x01000404, 0x17000000);
    finish_packet(db_dlist.list, cursor);
    start_packet(db_dlist.list);
}
