/* RAC5 role
 * Symbol: func_1B1558
 * Name: QueueColoredVertexStrip
 * Kind: descriptive
 * Subsystem: Rendering / Immediate geometry
 * Confidence: medium
 * Behavior: Queues a strip of vertices for the vertex program 0x16. The
 *   arguments are a count, an index list and 28-byte vertices (packed color,
 *   position, three further values). It does nothing without vertices or below
 *   three of them; a strip longer than 45 vertices is sent as two overlapping
 *   parts by calling itself. Otherwise it writes a flush packet, a primitive
 *   tag with the vertex count, three quadwords for each vertex with the color
 *   as four floats, zero words up to a quadword boundary and the call of the
 *   program, and closes the display list block.
 * Evidence: It uses the named dlib_displist_qw import and the display list
 *   record db_dlist, and the overlap of two vertices when splitting shows a
 *   triangle strip. func_0A6F18 selects the vertex program. The names of the
 *   vertex fields are inferred from the register list 0x412 of the tag.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1B1558; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1B1558 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Tag {
    int word[4];
} Tag;

typedef union GifTag {
    u128 all;
    struct {
        unsigned long count : 15;
        unsigned long end : 1;
        unsigned long pad : 30;
        unsigned long use_primitive : 1;
        unsigned long primitive : 11;
        unsigned long format : 2;
        unsigned long registers : 4;
        unsigned long names;
    } bits;
} GifTag;

typedef struct DisplayList {
    int pad00;
    unsigned int *next;
    char *tag;
} DisplayList;

typedef struct DisplayDouble {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Vertex {
    unsigned int color;
    Vec3 position;
    Vec3 normal;
} Vertex;

typedef struct PackedVertex {
    Vec4 position;
    Vec4 color;
    Vec4 normal;
} PackedVertex;

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern Tag D_0020FC90;

extern int func_0A6F18(int program);
extern void List_AddWords(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");

static inline void Flush(DisplayList *list)
{
    unsigned int *next;

    *(Tag *)list->tag = g_cntTag;
    next = list->next;
    next[0] = 0;
    next[1] = 0;
    next[2] = 0;
    next[3] = 0x13000000;
    list->next += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = (char *)list->next;
    list->next += 4;
}

static inline void Close(DisplayList *list)
{
    int size = ((char *)list->next - list->tag) >> 4;

    *(unsigned short *)list->tag = size - 1;
    list->tag = (char *)list->next;
    list->next += 4;
}

void func_1B1558(unsigned short count, const unsigned short *indices, const Vertex *vertices)
{
    DisplayDouble *lists = &db_dlist;
    GifTag tag;
    unsigned int *next;
    PackedVertex *packed;
    unsigned int i;

    func_0A6F18(0x16);
    List_AddWords(lists->list, 3, &D_0020FC90, 1);
    if (vertices == 0 || count < 3)
        return;
    if (count > 45) {
        int rest = count - 43;

        func_1B1558(45, indices, vertices);
        func_1B1558(rest, indices + 43, vertices);
        return;
    }
    tag.all = 0;
    tag.bits.count = count;
    tag.bits.end = 1;
    tag.bits.use_primitive = 1;
    tag.bits.primitive = 0x5C;
    tag.bits.registers = 3;
    tag.bits.names = 0x412;
    Flush(lists->list);
    *(Tag *)lists->list->tag = g_cntTag;
    next = lists->list->next;
    next[0] = 0x01000404;
    next[1] = 0;
    next[2] = 0;
    next[3] = 0x6C018000;
    next += 4;
    *(Tag *)next = *(Tag *)&tag;
    next += 4;
    next[0] = 0;
    next[1] = 0;
    next[2] = 0;
    next[3] = ((count * 3) << 16) | 0x6C008001;
    next += 4;
    packed = (PackedVertex *)next;
    for (i = 0; i < count; i++) {
        const Vertex *vertex = &vertices[indices[i]];

        packed->color.x = (float)(vertex->color & 0xFF);
        packed->color.y = (float)((vertex->color >> 8) & 0xFF);
        packed->color.z = (float)((vertex->color >> 16) & 0xFF);
        packed->color.w = (float)((vertex->color >> 24) & 0xFF);
        packed->normal.x = vertex->normal.x;
        packed->normal.y = vertex->normal.y;
        packed->normal.z = vertex->normal.z;
        packed->normal.w = 1.0f;
        packed->position.x = vertex->position.x;
        packed->position.y = vertex->position.y;
        packed->position.z = vertex->position.z;
        packed->position.w = 1.0f;
        packed++;
    }
    next = (unsigned int *)packed;
    while ((unsigned int)next & 0xF)
        *next++ = 0;
    next[0] = 0x01000404;
    next[1] = 0;
    next[2] = 0;
    next[3] = 0x17000000;
    next += 4;
    lists->list->next = next;
    Close(lists->list);
}
