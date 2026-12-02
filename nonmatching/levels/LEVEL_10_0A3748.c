/* USA LEVEL_10.REL at 0x0A3748. Retained textured quad packet.
 * Pinned GNU EE links 944 bytes. Retail has 948 bytes. The first differing word is at
 * +0x00 in the stack frame setup. Revisit with a measured R5900
 * quadword-save profile that also preserves the defined argument roles.
 */
typedef unsigned int Word;

typedef struct __attribute__((packed, aligned(4))) {
    unsigned long long lo, hi;
} DisplayTag;

typedef struct {
    char reserved[4];
    Word *current;
    Word *begin;
} DisplayList;

typedef struct {
    char reserved[0x54];
    DisplayList *list;
} DisplayContext;

typedef struct { float u, v, q; } TextureCoordinate;
typedef struct { float x, y, z, w; } Position;

extern DisplayContext db_dlist;
extern DisplayTag g_cntTag;
extern DisplayTag D_001FF880;
extern Word *D_002A83D0;
extern int func_0A2E20(int microcode);

static __inline__ void packet_header(Word *p, Word cycle, Word command)
{
    D_002A83D0 = p;
    *p = cycle;
    *++D_002A83D0 = 0;
    *++D_002A83D0 = 0;
    *++D_002A83D0 = command;
}

static __inline__ void texture_coordinate(TextureCoordinate *dst, const float *src)
{
    dst->u = src[0];
    dst->v = src[1];
    dst->q = 1.0f;
}

static __inline__ void position(Position *dst, const float *src)
{
    dst->x = src[0];
    dst->y = src[1];
    dst->z = src[2];
    dst->w = 1.0f;
}

void func_0A3748(const float *p0, const float *uv0, const float *p1, const float *uv1,
             const float *p3, const float *uv3, const float *p2, const float *uv2,
             Word color)
{
    Word *out;
    DisplayList *list;
    TextureCoordinate *uv;
    Position *vertex;

    func_0A2E20(3);
    *(DisplayTag *)db_dlist.list->begin = g_cntTag;
    out = db_dlist.list->current;
    color = (color & 0x00FFFFFFu) | ((color >> 1) & 0x7F000000u);

    packet_header(out, 0x01000404u, 0x6C018000u);
    out += 4;
    *(DisplayTag *)out = D_001FF880;
    out += 4;
    packet_header(out, 0x01000103u, 0x68048001u);
    uv = (TextureCoordinate *)(out + 4);
    texture_coordinate(&uv[0], uv0);
    texture_coordinate(&uv[1], uv1);
    texture_coordinate(&uv[2], uv2);
    texture_coordinate(&uv[3], uv3);
    out = (Word *)(uv + 4);

    packet_header(out, 0x01000103u, 0x6E048002u);
    out[7] = color;
    out[4] = color;
    out[5] = color;
    out[6] = color;
    packet_header(out + 8, 0, 0x6C048003u);
    vertex = (Position *)(out + 12);
    position(&vertex[0], p0);
    position(&vertex[1], p1);
    position(&vertex[2], p2);
    position(&vertex[3], p3);
    D_002A83D0 = out + 28;
    out[28] = 0x01000404u;
    *++D_002A83D0 = 0x13000000u;
    *++D_002A83D0 = 0;
    *++D_002A83D0 = 0x17000000u;
    ++D_002A83D0;
    db_dlist.list->current = out + 32;

    list = db_dlist.list;
    *(unsigned short *)list->begin =
        (((char *)list->current - (char *)list->begin) >> 4) - 1;
    list->begin = list->current;
    list->current += 4;
}
