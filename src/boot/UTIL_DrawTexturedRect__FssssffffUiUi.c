/* RAC5 role
 * Symbol: UTIL_DrawTexturedRect__FssssffffUiUi
 * Name: UTIL_DrawTexturedRect
 * Kind: recovered
 * Subsystem: Graphics / Immediate drawing
 * Confidence: high
 * Behavior: Appends a textured rectangle in one color to the current display
 *   list. It selects microcode 0, writes the drawing tag with the current
 *   blend flag, then the four texture coordinates built from the two corner
 *   pairs, the color with every channel halved, and the four corners at the
 *   given depth. At the end it closes the open tag with the number of
 *   quadwords written and opens the next one, unless the write pointer is not
 *   on a 16-byte boundary.
 * Evidence: The boot symbol table names this address, and level copies have
 *   the same body. db_dlist holds the current list record at +0x54 and
 *   g_cntTag is the tag template. The fields of the drawing tag match a GIF
 *   tag with four vertices of ST, RGBAQ and XYZ data.
 * Scope: SCUS_976.15, BOOT 0x01E8B3A8, one placement
 */

/* USA boot 0x01E8B3A8, 1324 bytes. */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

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
extern unsigned char g_SYSTEM_BlendEnabled;
extern unsigned int *D_01F7E3F0;

extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);

static inline void Command(Packet *packet, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_01F7E3F0 = packet->word;
    *D_01F7E3F0 = a;
    D_01F7E3F0++;
    *D_01F7E3F0 = b;
    D_01F7E3F0++;
    *D_01F7E3F0 = c;
    D_01F7E3F0++;
    *D_01F7E3F0 = d;
}

static inline GifTag DrawTag(int count, unsigned long blend)
{
    GifTag tag;

    tag.quad = 0;
    tag.bits.nloop = count;
    tag.bits.eop = 1;
    tag.bits.pre = 1;
    tag.bits.prim = (blend << 6) | 0x11C;
    tag.bits.nreg = 3;
    tag.bits.regs = 0x413;
    return tag;
}

static inline void SetCoord(Vec2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

static inline void SetCorner(Vec3 *out, int x, int y, unsigned int depth)
{
    out->x = (float)x;
    out->y = (float)y;
    out->z = (float)depth;
}

void UTIL_DrawTexturedRect__FssssffffUiUi(short x, short y, short width, short height, float s0, float t0, float s1, float t1, unsigned int color,
                 unsigned int depth)
{
    DisplayState *state = &db_dlist;
    DisplayList *list;
    int size;
    Packet *packet;
    Vec2 *coord;
    Vec3 *corner;
    GifTag tag;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0);
    tag = DrawTag(4, g_SYSTEM_BlendEnabled);
    *state->current->tag = g_cntTag;
    packet = state->current->write;
    Command(packet, 0x01000404, 0, 0, 0x6C018000);
    packet++;
    *packet = tag.packet;
    packet++;
    Command(packet, 0x01000103, 0, 0, 0x64048001);
    packet++;
    coord = (Vec2 *)packet;
    SetCoord(&coord[0], s0, t0);
    SetCoord(&coord[1], s1, t0);
    SetCoord(&coord[2], s0, t1);
    SetCoord(&coord[3], s1, t1);
    packet += 2;
    Command(packet, 0, 0, 0, 0x6E048002);
    packet++;
    color = (color >> 1) & 0x7F7F7F7F;
    packet->word[0] = color;
    packet->word[1] = color;
    packet->word[2] = color;
    packet->word[3] = color;
    packet++;
    Command(packet, 0, 0, 0, 0x68048003);
    packet++;
    corner = (Vec3 *)packet;
    SetCorner(corner, x, y, depth);
    corner++;
    SetCorner(corner, x + width, y, depth);
    corner++;
    SetCorner(corner, x, y + height, depth);
    corner++;
    SetCorner(corner, x + width, y + height, depth);
    corner++;
    packet = (Packet *)corner;
    Command(packet, 0x01000404, 0, 0, 0x17000000);
    D_01F7E3F0++;
    packet++;
    if (((int)packet & 0xF) == 0) {
        state->current->write = packet;
        list = state->current;
        size = list->write - list->tag;
        *(unsigned short *)list->tag = size - 1;
        list->tag = list->write;
        list->write++;
    }
}
