/* RAC5 role
 * Symbol: UTIL_Draw2DLine__FP4VEC3UiUi
 * Name: UTIL_Draw2DLine
 * Kind: recovered
 * Subsystem: Graphics / Immediate drawing
 * Confidence: high
 * Behavior: Appends a line between two screen points in one colour and at
 *   one depth to the current display list. It turns texturing off, selects
 *   microcode 0, and draws with antialiasing instead of blending when the
 *   antialias flag is set and the colour is opaque. It writes the drawing tag,
 *   four copies of the colour with halved alpha and four corners, of which
 *   only the second uses the end point, then closes the open tag and opens the
 *   next one.
 * Evidence: The mangled boot symbol names the function and its parameters,
 *   and DrawVLINE calls it with a line record. db_dlist holds the current
 *   list, g_cntTag is the tag template and g_bTryAntialias selects
 *   antialiasing. D_01F7E3F4 is a shared write cursor of this file.
 * Scope: SCUS_976.15, BOOT 0x01E8B8E8, one placement
 */

/* USA boot 0x01E8B8E8, 1288 bytes. */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned int word[4];
} Packet;

typedef union {
    u128 quad;
    struct {
        unsigned long nloop : 15;
        unsigned long eop : 1;
        unsigned long pad16 : 30;
        unsigned long pre : 1;
        unsigned long prim : 11;
        unsigned long flg : 2;
        unsigned long nreg : 4;
        unsigned long regs;
    } bits;
    Packet packet;
} GifTag;

typedef struct {
    int pad00;
    Packet *write;
    Packet *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *current;
} DisplayState;

extern DisplayState db_dlist;
extern Packet g_cntTag;
extern unsigned int *D_01F7E3F4;
extern unsigned char g_bTryAntialias;

extern void dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(
    DisplayList *list, int context, unsigned long tex0, unsigned long tex1, unsigned long alpha, unsigned long test);
extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);

static inline void Command(unsigned int *out, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_01F7E3F4 = out;
    *D_01F7E3F4 = a;
    D_01F7E3F4++;
    *D_01F7E3F4 = b;
    D_01F7E3F4++;
    *D_01F7E3F4 = c;
    D_01F7E3F4++;
    *D_01F7E3F4 = d;
}

static inline void Close(DisplayList *list)
{
    int size = list->write - list->tag;

    *(unsigned short *)list->tag = size - 1;
    list->tag = list->write;
    list->write++;
}

void UTIL_Draw2DLine__FP4VEC3UiUi(VEC3 *points, unsigned int color, unsigned int depth)
{
    unsigned int *out;
    unsigned int *colors;
    VEC3 *pos;
    unsigned int i;
    unsigned int corner;
    GifTag tag;
    DisplayState *state = &db_dlist;
    unsigned long antialias = 0;
    unsigned long blend = 1;
    unsigned int count = 4;

    dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl(state->current, 1, 0, 1, 0x44, 0x7F00000000);
    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0);
    if (g_bTryAntialias && (color & 0xFF000000) == 0xFF000000) {
        blend = 0;
        antialias = 1;
    }
    tag.quad = 0;
    tag.bits.nloop = count;
    tag.bits.eop = 1;
    tag.bits.pre = 1;
    tag.bits.prim = 9 | (blend << 6) | (antialias << 7) | 0x100;
    tag.bits.nreg = 3;
    tag.bits.regs = 0x413;
    *state->current->tag = g_cntTag;
    out = state->current->write->word;
    Command(out, 0x01000404, 0, 0, 0x6C018000);
    out += 4;
    *(Packet *)out = tag.packet;
    out += 4;
    Command(out, 0x01000103, 0, 0, (count << 16) | 0x6E008002);
    colors = out + 4;
    color = ((color >> 1) & 0x7F000000) | (color & 0xFFFFFF);
    for (i = 0; i < 4; i++)
        *colors++ = color;
    out = colors;
    while ((unsigned int)out & 15)
        *out++ = 0;
    Command(out, 0, 0, 0, (count << 16) | 0x68008003);
    out += 4;
    pos = (VEC3 *)out;
    corner = 0;
    pos[corner].x = points[0].x;
    pos[corner].y = points[0].y;
    pos[corner].z = (float)depth;
    corner++;
    pos[corner].x = points[1].x;
    pos[corner].y = points[1].y;
    pos[corner].z = (float)depth;
    corner++;
    pos[corner].x = points[0].x;
    pos[corner].y = points[0].y;
    pos[corner].z = (float)depth;
    corner++;
    pos[corner].x = points[0].x;
    pos[corner].y = points[0].y;
    pos[corner].z = (float)depth;
    pos += count;
    out = (unsigned int *)pos;
    while ((unsigned int)out & 15)
        *out++ = 0;
    Command(out, 0x01000404, 0, 0, 0x17000000);
    D_01F7E3F4++;
    out += 4;
    state->current->write = (Packet *)out;
    Close(state->current);
}
