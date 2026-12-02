/* LEVEL_07.REL:0x0A4630.
 * Emits UV, color and position streams into a display list, then finalizes the packet count.
 * pinned / gnu-ee-trial links 992 of 948 bytes.
 * 247 differing words, first at +0x0.
 * Reopen by reviewing the following condition.
 * Recover the original packet cursor lifetimes and test a qualified quad-save route on that source.
 */
struct GifTag {
    unsigned int words[4];
};

struct DisplayList {
    char pad00[4];
    unsigned int *current;
    unsigned int *begin;
};

struct DisplayContext {
    char pad00[0x54];
    struct DisplayList *list;
};

extern struct DisplayContext db_dlist;
extern struct GifTag g_cntTag, D_0020AB80;
extern unsigned int *D_002B48D0;
extern int func_0A3D08(int);

static __inline__ void vif_header(unsigned int *where, unsigned int cycle,
                                   unsigned int first, unsigned int last)
{
    D_002B48D0 = where;
    *D_002B48D0 = cycle;
    *++D_002B48D0 = first;
    *++D_002B48D0 = 0;
    D_002B48D0[1] = last;
}

static __inline__ void texture_vertex(float *out, const float *uv)
{
    out[0] = uv[0];
    out[1] = uv[1];
    out[2] = 1.0f;
}

static __inline__ void position_vertex(float *out, const float *xyz)
{
    out[0] = xyz[0];
    out[1] = xyz[1];
    out[2] = xyz[2];
    out[3] = 1.0f;
}

void func_0A4630(const float *xyz0, const float *uv0,
                 const float *xyz1, const float *uv1,
                 const float *xyz3, const float *uv3,
                 const float *xyz2, const float *uv2,
                 unsigned int color)
{
    unsigned int *packet;
    struct DisplayList *list;
    unsigned int packed_color =
        ((color >> 1) & 0x7F000000) | (color & 0x00FFFFFF);

    func_0A3D08(3);
    *(struct GifTag *)db_dlist.list->begin = g_cntTag;
    packet = db_dlist.list->current;

    vif_header(packet,      0x01000404, 0, 0x6C018000);
    *(struct GifTag *)(packet + 4) = D_0020AB80;
    vif_header(packet + 8,  0x01000103, 0, 0x68048001);
    texture_vertex((float *)(packet + 12), uv0);
    texture_vertex((float *)(packet + 15), uv1);
    texture_vertex((float *)(packet + 18), uv2);
    texture_vertex((float *)(packet + 21), uv3);

    vif_header(packet + 24, 0x01000103, 0, 0x6E048002);
    packet[31] = packed_color;
    packet[28] = packed_color;
    packet[29] = packed_color;
    packet[30] = packed_color;

    vif_header(packet + 32, 0, 0, 0x6C048003);
    position_vertex((float *)(packet + 36), xyz0);
    position_vertex((float *)(packet + 40), xyz1);
    position_vertex((float *)(packet + 44), xyz2);
    position_vertex((float *)(packet + 48), xyz3);
    vif_header(packet + 52, 0x01000404, 0x13000000, 0x17000000);
    D_002B48D0 += 2;

    db_dlist.list->current = packet + 56;
    list = db_dlist.list;
    *(unsigned short *)list->begin =
        ((char *)list->current - (char *)list->begin) / 16 - 1;
    list->begin = list->current;
    list->current += 4;
}
