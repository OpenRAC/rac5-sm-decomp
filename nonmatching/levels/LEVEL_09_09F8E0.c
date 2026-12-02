/* LEVEL_09.REL 0x09F8E0..0x09FC94 (exclusive).
 * 976/948 linked bytes, first differing byte +0x0.
 * Review packet-cursor aliasing and the lifetime of the incoming vector pointers.
 */
struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Tag { unsigned int words[4]; };

struct DisplayList {
    char leading[4];
    unsigned int *cursor;
    unsigned int *tag;
};

struct DoubleBuffer {
    char leading[0x54];
    struct DisplayList *current;
};

extern struct DoubleBuffer db_dlist;
extern struct Tag g_cntTag;
extern struct Tag D_001E0680;
extern unsigned int *D_00286750;

extern int func_09EFB8(int);

static __inline__ void write_uv(float *out, const struct Vec2 *uv)
{
    out[0] = uv->x;
    out[1] = uv->y;
    out[2] = 1.0f;
}

static __inline__ void write_position(float *out, const struct Vec3 *point)
{
    out[0] = point->x;
    out[1] = point->y;
    out[2] = point->z;
    out[3] = 1.0f;
}

void func_09F8E0(const struct Vec3 *v0, const struct Vec2 *uv0,
          const struct Vec3 *v1, const struct Vec2 *uv1,
          const struct Vec3 *v2, const struct Vec2 *uv2,
          const struct Vec3 *v3, const struct Vec2 *uv3, unsigned int color)
{
    unsigned int *packet;
    struct DisplayList *list;

    func_09EFB8(3);
    *(struct Tag *)db_dlist.current->tag = g_cntTag;

    packet = db_dlist.current->cursor;
    D_00286750 = packet;
    *D_00286750 = 0x01000404;
    *++D_00286750 = 0;
    *++D_00286750 = 0;
    D_00286750[1] = 0x6c018000;
    *(struct Tag *)(packet + 4) = D_001E0680;

    D_00286750 = packet + 8;
    *D_00286750 = 0x01000103;
    *++D_00286750 = 0;
    *++D_00286750 = 0;
    D_00286750[1] = 0x68048001;
    write_uv((float *)(packet + 12), uv0);
    write_uv((float *)(packet + 15), uv1);
    write_uv((float *)(packet + 18), uv3);
    write_uv((float *)(packet + 21), uv2);

    D_00286750 = packet + 24;
    *D_00286750 = 0x01000103;
    *++D_00286750 = 0;
    *++D_00286750 = 0;
    D_00286750[1] = 0x6e048002;
    color = ((color >> 1) & 0x7f000000u) | (color & 0x00ffffffu);
    packet[31] = color;
    packet[28] = color;
    packet[29] = color;
    packet[30] = color;

    D_00286750 = packet + 32;
    *D_00286750 = 0;
    *++D_00286750 = 0;
    *++D_00286750 = 0;
    D_00286750[1] = 0x6c048003;
    write_position((float *)(packet + 36), v0);
    write_position((float *)(packet + 40), v1);
    write_position((float *)(packet + 44), v3);
    write_position((float *)(packet + 48), v2);

    D_00286750 = packet + 52;
    *D_00286750 = 0x01000404;
    *++D_00286750 = 0x13000000;
    *++D_00286750 = 0;
    *++D_00286750 = 0x17000000;
    ++D_00286750;

    db_dlist.current->cursor = packet + 56;
    list = db_dlist.current;
    *(unsigned short *)list->tag = ((int)(list->cursor - list->tag) >> 2) - 1;
    list->tag = list->cursor;
    list->cursor += 4;
}
