/*
 * USA LEVEL_02.REL 0x0A8F40. pinned GCC, GNU EE assembler, SN linker, -quiet -O2
 * -G0.
 * 976 of 948 bytes, 244 differing words, first changed byte +0x0.
 * Same quad-packet role as LEVEL_01 0A2630 and retained boot
 * UTIL_Draw3DTexturedQuad. Four interleaved vertex and UV pointer pairs and a
 * stack color argument. The accepted microcode selector takes and returns an int.
 * Find a qualified route preserving the live full-width EE registers across
 * microcode selection and the original packet assembly.
 */

typedef unsigned int Word;

struct Vec2 { float u, v; };
struct Vec3 { float x, y, z; };
struct Tag { Word words[4]; };

struct DisplayList {
    char pad00[4];
    Word *write;
    Word *tag;
};

struct DisplayListState {
    char pad00[0x54];
    struct DisplayList *current;
};

extern struct DisplayListState db_dlist;
extern struct Tag g_cntTag;
extern struct Tag D_0020B840;
extern Word *D_002B64D0;
extern int func_0A8618(int microcode);

static __inline__ void append_word(Word value)
{
    *D_002B64D0++ = value;
}

static __inline__ void write_uv(float *dest, const struct Vec2 *uv)
{
    dest[0] = uv->u;
    dest[1] = uv->v;
    dest[2] = 1.0f;
}

static __inline__ void write_vertex(float *dest, const struct Vec3 *vertex)
{
    dest[0] = vertex->x;
    dest[1] = vertex->y;
    dest[2] = vertex->z;
    dest[3] = 1.0f;
}

void func_0A8F40(const struct Vec3 *vertex0, const struct Vec2 *uv0,
                 const struct Vec3 *vertex1, const struct Vec2 *uv1,
                 const struct Vec3 *vertex3, const struct Vec2 *uv3,
                 const struct Vec3 *vertex2, const struct Vec2 *uv2,
                 Word color)
{
    struct DisplayList *list;
    Word *packet;
    float *values;
    Word vif_color;

    func_0A8618(3);
    *(struct Tag *)db_dlist.current->tag = g_cntTag;
    list = db_dlist.current;
    packet = list->write;
    vif_color = (color & 0x00ffffff) | ((color >> 1) & 0x7f000000);

    D_002B64D0 = packet;
    append_word(0x01000404);
    append_word(0);
    append_word(0);
    append_word(0x6c018000);
    packet += 4;
    *(struct Tag *)packet = D_0020B840;

    D_002B64D0 = packet + 4;
    append_word(0x01000103);
    append_word(0);
    append_word(0);
    append_word(0x68048001);
    values = (float *)(packet + 8);
    write_uv(values, uv0);
    write_uv(values + 3, uv1);
    write_uv(values + 6, uv2);
    write_uv(values + 9, uv3);

    packet += 20;
    D_002B64D0 = packet;
    append_word(0x01000103);
    append_word(0);
    append_word(0);
    append_word(0x6e048002);
    packet[4] = vif_color;
    packet[5] = vif_color;
    packet[6] = vif_color;
    packet[7] = vif_color;

    D_002B64D0 = packet + 8;
    append_word(0);
    append_word(0);
    append_word(0);
    append_word(0x6c048003);
    values = (float *)(packet + 12);
    write_vertex(values, vertex0);
    write_vertex(values + 4, vertex1);
    write_vertex(values + 8, vertex2);
    write_vertex(values + 12, vertex3);

    D_002B64D0 = packet + 28;
    append_word(0x01000404);
    append_word(0x13000000);
    append_word(0);
    append_word(0x17000000);

    db_dlist.current->write = packet + 32;
    list = db_dlist.current;
    *(unsigned short *)list->tag = (unsigned short)(((list->write - list->tag) >> 2) - 1);
    list->tag = list->write;
    list->write += 4;
}
