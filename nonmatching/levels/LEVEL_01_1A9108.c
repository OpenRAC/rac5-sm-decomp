/* USA LEVEL_01.REL:1A9108. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 788 of 884 bytes, 219 differing words. First byte at +0x0.
 * Reopen when a supported C representation for the GIF tag fields produces the
 * original packed initialization and independent accepted data or call bindings
 * are found for each placement.
 */

typedef struct {
    unsigned int word[4];
} Quadword;

typedef struct {
    unsigned int unused;
    void *write;
    Quadword *tag;
} DisplayList;

typedef struct {
    char reserved[0x54];
    DisplayList *list;
} DisplayLists;

typedef struct {
    unsigned int attribute_index;
    float first[3];
    float second[3];
} Vertex;

typedef struct {
    float first[4];
    Quadword attributes;
    float second[4];
} PacketVertex;

extern DisplayLists db_dlist;
extern Quadword g_cntTag[];
extern Quadword D_001F67D0[];
extern int func_0A1D08(int microcode);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(DisplayList *, int, Quadword *, int);

void func_1A9108(unsigned short count, const unsigned short *indices,
                 const Vertex *vertices, const Quadword *attributes)
{
    DisplayList *list;
    unsigned int *word;
    PacketVertex *packet;
    unsigned int i;
    Quadword header;

    func_0A1D08(0x16);
    dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(db_dlist.list, 3, D_001F67D0, 1);
    if (vertices == 0 || count < 3)
        return;

    if (count >= 46) {
        func_1A9108(45, indices, vertices, attributes);
        func_1A9108(count - 43, indices + 43, vertices, attributes);
        return;
    }

    header.word[0] = (count & 0x7FFF) | 0x8000;
    header.word[1] = 0x302E4000;
    header.word[2] = 0x412;
    header.word[3] = 0;

    list = db_dlist.list;
    *list->tag = g_cntTag[0];
    word = list->write;
    word[3] = 0x13000000;
    word[0] = 0;
    word[1] = 0;
    word[2] = 0;
    list->write = word + 4;
    ((unsigned short *)list->tag)[0] = 1;
    list->tag = list->write;
    list->write = (unsigned int *)list->write + 4;

    *db_dlist.list->tag = g_cntTag[0];
    word = db_dlist.list->write;
    word[3] = 0x6C018000;
    word[0] = 0x01000404;
    word[1] = 0;
    word[2] = 0;
    *(Quadword *)(word + 4) = header;
    word[8] = 0;
    word[9] = 0;
    word[11] = ((unsigned int)count * 3 << 16) | 0x6C008001;
    word[10] = 0;

    packet = (PacketVertex *)(word + 12);
    for (i = 0; i < count; ++i, ++packet) {
        const Vertex *vertex = &vertices[*indices++];
        packet->attributes = attributes[vertex->attribute_index];
        packet->second[0] = vertex->second[0];
        packet->second[1] = vertex->second[1];
        packet->second[3] = 1.0f;
        packet->second[2] = vertex->second[2];
        packet->first[0] = vertex->first[0];
        packet->first[1] = vertex->first[1];
        packet->first[3] = 1.0f;
        packet->first[2] = vertex->first[2];
    }

    word = (unsigned int *)packet;
    while ((unsigned int)word & 15)
        *word++ = 0;
    word[3] = 0x17000000;
    word[0] = 0x01000404;
    word[1] = 0;
    word[2] = 0;
    db_dlist.list->write = word + 4;

    list = db_dlist.list;
    ((unsigned short *)list->tag)[0] =
        (((int)list->write - (int)list->tag) >> 4) - 1;
    list->tag = list->write;
    list->write = (unsigned int *)list->write + 4;
}
