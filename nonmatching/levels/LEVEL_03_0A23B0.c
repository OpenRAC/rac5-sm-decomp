/* LEVEL_03.REL 0x0A23B0. Isolated pinned link gives 1008/948 bytes and 252
 * differing words from +0x0. Appends the four positions, texture
 * coordinates and color to a draw packet. Recover the command write
 * schedule and establish a level compiler route for the observed quadword
 * callee saves.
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

extern unsigned int *D_002B9E50;
extern struct DisplayTag D_0020EF00;
extern void func_0A1A88(int);

static __inline__ void write_commands(unsigned int *start, unsigned int first,
                                      unsigned int second, unsigned int third,
                                      unsigned int fourth)
{
    D_002B9E50 = start;
    *D_002B9E50 = first;
    *++D_002B9E50 = second;
    *++D_002B9E50 = third;
    *++D_002B9E50 = fourth;
}

static __inline__ void write_uv(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = 1.0f;
}

static __inline__ void write_position(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = 1.0f;
}

void func_0A23B0(const float *p0, const float *uv0, const float *p1,
                 const float *uv1, const float *p2, const float *uv2,
                 const float *p3, const float *uv3, unsigned int color)
{
    struct DisplayList *list;
    unsigned int *cursor;
    unsigned int *channels;
    unsigned int *positions;

    func_0A1A88(3);
    list = *(struct DisplayList **)(db_dlist + 0x54);
    *list->tag = g_cntTag[0];
    cursor = list->cursor;
    write_commands(cursor, 0x01000404, 0, 0, 0x6c018000);
    *(struct DisplayTag *)(cursor + 4) = D_0020EF00;

    write_commands(cursor + 8, 0x01000103, 0, 0, 0x68048001);
    write_uv((float *)(cursor + 12), uv0);
    write_uv((float *)(cursor + 15), uv1);
    write_uv((float *)(cursor + 18), uv3);
    write_uv((float *)(cursor + 21), uv2);

    channels = cursor + 24;
    write_commands(channels, 0x01000103, 0, 0, 0x6e048002);
    color = (color & 0xffffffu) | ((color >> 1) & 0x7f000000u);
    channels[7] = color;
    channels[4] = color;
    channels[5] = color;
    channels[6] = color;

    positions = channels + 8;
    write_commands(positions, 0, 0, 0, 0x6c048003);
    write_position((float *)(positions + 4), p0);
    write_position((float *)(positions + 8), p1);
    write_position((float *)(positions + 12), p3);
    write_position((float *)(positions + 16), p2);

    write_commands(positions + 20, 0x01000404, 0x13000000, 0, 0x17000000);
    ++D_002B9E50;
    list = *(struct DisplayList **)(db_dlist + 0x54);
    list->cursor = positions + 24;
    list = *(struct DisplayList **)(db_dlist + 0x54);
    *(unsigned short *)list->tag =
        ((char *)list->cursor - (char *)list->tag) / 16 - 1;
    list->tag = (struct DisplayTag *)list->cursor;
    list->cursor += 4;
}
