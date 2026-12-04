/* LEVEL_04.REL 0x0A7840, 948-byte body.
 * Writes the textured quad command stream using four positions, four texture-coordinate pairs, and the caller-supplied color.
 * The pinned route links 1024 of 948 bytes, with 255 differing words from +0x0.
 * Recover a placement-qualified quad-save route and the exact packet cursor expression and store schedule.
 */
typedef unsigned int u32;

typedef union {
    u32 word[4];
    unsigned short count;
} GifTag;

typedef struct {
    int pad00;
    u32 *next;
    GifTag *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *current;
} DisplayLists;

extern DisplayLists db_dlist;
extern GifTag g_cntTag;
extern GifTag D_0020FD40;
extern u32 *D_002B97D0;
extern void SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int) __asm__("func_0A6F18");

static __inline__ void vif_header(u32 *word, u32 cycle, u32 unpack)
{
    D_002B97D0 = word;
    word[0] = cycle;
    *++D_002B97D0 = 0;
    *++D_002B97D0 = 0;
    *++D_002B97D0 = unpack;
}

static __inline__ void texture_coordinates(float *out, const float *uv)
{
    out[0] = uv[0];
    out[1] = uv[1];
    out[2] = 1.0f;
}

static __inline__ void vertex(float *out, const float *xyz)
{
    out[0] = xyz[0];
    out[1] = xyz[1];
    out[2] = xyz[2];
    out[3] = 1.0f;
}

void func_0A7840(const float *p0, const float *uv0, const float *p1,
                 const float *uv1, const float *p3, const float *uv3,
                 const float *p2, const float *uv2, u32 rgba)
{
    DisplayList *list;
    u32 *packet;
    u32 *colors;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(3);
    list = db_dlist.current;
    *list->tag = g_cntTag;
    packet = list->next;

    vif_header(packet, 0x01000404, 0x6c018000);
    *(GifTag *)(packet + 4) = D_0020FD40;
    vif_header(packet + 8, 0x01000103, 0x68048001);
    texture_coordinates((float *)(packet + 12), uv0);
    texture_coordinates((float *)(packet + 15), uv1);
    texture_coordinates((float *)(packet + 18), uv2);
    texture_coordinates((float *)(packet + 21), uv3);

    colors = packet + 24;
    vif_header(colors, 0x01000103, 0x6e048002);
    rgba = (rgba & 0x00ffffff) | ((rgba >> 1) & 0x7f000000);
    colors[7] = rgba;
    colors[4] = rgba;
    colors[5] = rgba;
    colors[6] = rgba;
    vif_header(colors + 8, 0, 0x6c048003);

    vertex((float *)(colors + 12), p0);
    vertex((float *)(colors + 16), p1);
    vertex((float *)(colors + 20), p2);
    vertex((float *)(colors + 24), p3);

    D_002B97D0 = colors + 28;
    *D_002B97D0 = 0x01000404;
    *++D_002B97D0 = 0x13000000;
    *++D_002B97D0 = 0;
    *++D_002B97D0 = 0x17000000;
    ++D_002B97D0;

    db_dlist.current->next = colors + 32;
    list = db_dlist.current;
    list->tag->count = ((char *)list->next - (char *)list->tag) / 16 - 1;
    list->tag = (GifTag *)list->next;
    list->next += 4;
}
