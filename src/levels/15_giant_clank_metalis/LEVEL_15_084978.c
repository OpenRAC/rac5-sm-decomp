/* RAC5 role
 * Symbol: func_084978
 * Name: UTIL_DrawTexturedRect
 * Kind: descriptive
 * Subsystem: Renderer / Display list
 * Confidence: high
 * Behavior: Appends a textured rectangle in one color to the current display
 *   list. It selects microcode 0, writes the drawing tag with the current
 *   blend flag, then the four texture coordinates built from the two corner
 *   pairs, the color with every channel halved, and the four corners at the
 *   given depth. At the end it closes the open tag with the number of
 *   quadwords written and opens the next one, unless the write pointer is not
 *   on a 16-byte boundary.
 * Evidence: db_dlist holds the current list record at +0x54 with its write
 *   pointer and open tag; g_cntTag is the tag template. The fields of the
 *   drawing tag match a GIF tag with four vertices of ST, RGBAQ and XYZ data,
 *   and the commands match VIF unpack codes. D_0014B431 supplies the blend
 *   bit; who sets it is not described here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x084978, LEVEL_21.REL + 0x084978; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x084978 */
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
extern unsigned char D_0014B431;
extern unsigned int *D_001CB448;

extern int func_082600(int microcode);

static inline void Command(Packet *packet, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_001CB448 = packet->word;
    *D_001CB448 = a;
    D_001CB448++;
    *D_001CB448 = b;
    D_001CB448++;
    *D_001CB448 = c;
    D_001CB448++;
    *D_001CB448 = d;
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

void func_084978(short x, short y, short width, short height, float s0, float t0, float s1, float t1, unsigned int color,
                 unsigned int depth)
{
    DisplayState *state = &db_dlist;
    DisplayList *list;
    int size;
    Packet *packet;
    Vec2 *coord;
    Vec3 *corner;
    GifTag tag;

    func_082600(0);
    tag = DrawTag(4, D_0014B431);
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
    D_001CB448++;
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
