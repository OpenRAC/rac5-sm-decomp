/* RAC5 role
 * Symbol: func_084EA8
 * Name: DrawRotatedTexturedRectangle
 * Kind: descriptive
 * Subsystem: Interface / Primitive drawing
 * Confidence: high
 * Behavior: Appends a textured rectangle to the display list. It writes the
 *   drawing tag, the four texture coordinate pairs and the four colors halved
 *   per channel, then turns the corners around the rectangle center by the
 *   given angle and writes them with the given depth, and closes the packet
 *   when the write position is aligned.
 * Evidence: The packets are written through D_001CB44C with the same helper
 *   steps as the sibling rectangle functions of this file and the display list
 *   is taken from db_dlist. The corner offsets come from half the width and
 *   height, rotated with cosf and sinf. func_082600(0) selects the drawing
 *   program; D_0014B431 goes to the blend bit of the drawing tag.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x084EA8, LEVEL_21.REL + 0x084EA8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x084EA8 */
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
extern unsigned int *D_001CB44C;

extern int func_082600(int microcode);
extern float cosf(float);
extern float sinf(float);

static inline void Command(Packet *packet, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_001CB44C = packet->word;
    *D_001CB44C = a;
    D_001CB44C++;
    *D_001CB44C = b;
    D_001CB44C++;
    *D_001CB44C = c;
    D_001CB44C++;
    *D_001CB44C = d;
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

static inline void Set2(Vec2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

void func_084EA8(float left, float top, float right, float bottom, float angle, short x, short y, short width, short height,
                 unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3, unsigned int depth)
{
    DisplayState *state = &db_dlist;
    DisplayList *list;
    int size;
    Packet *packet;
    Vec2 *uv;
    Vec3 *vertex;
    float c;
    float s;
    int i;
    float center_x;
    float center_y;
    GifTag tag;

    func_082600(0);
    center_x = (float)x;
    center_y = (float)y;
    tag = DrawTag(4, D_0014B431);
    *state->current->tag = g_cntTag;
    packet = state->current->write;
    color0 = (color0 >> 1) & 0x7F7F7F7F;
    color1 = (color1 >> 1) & 0x7F7F7F7F;
    color2 = (color2 >> 1) & 0x7F7F7F7F;
    color3 = (color3 >> 1) & 0x7F7F7F7F;
    Command(packet, 0x01000404, 0, 0, 0x6C018000);
    packet++;
    *packet = tag.packet;
    packet++;
    Command(packet, 0x01000103, 0, 0, 0x64048001);
    packet++;
    uv = (Vec2 *)packet;
    Set2(&uv[0], left, top);
    Set2(&uv[1], right, top);
    Set2(&uv[2], left, bottom);
    Set2(&uv[3], right, bottom);
    packet += 2;
    Command(packet, 0, 0, 0, 0x6E048002);
    packet++;
    packet->word[0] = color0;
    packet->word[1] = color1;
    packet->word[2] = color2;
    packet->word[3] = color3;
    packet++;
    Command(packet, 0, 0, 0, 0x68048003);
    packet++;
    c = cosf(angle);
    s = sinf(angle);
    {
        int w = width >> 1;
        int h = height >> 1;
        float half_width = (float)w;
        float half_height = (float)h;
        Vec2 corners[4] = {{-half_width, -half_height}, {half_width, -half_height}, {-half_width, half_height}, {half_width, half_height}};

        vertex = (Vec3 *)packet;
        for (i = 0; i < 4; i++) {
            float cx = corners[i].x;
            float cy = corners[i].y;

            corners[i].x = center_x + half_width + (cx * c - cy * s);
            corners[i].y = center_y + half_height + (cy * c + cx * s);
            vertex->x = corners[i].x;
            vertex->y = corners[i].y;
            vertex->z = (float)depth;
            vertex++;
        }
    }
    packet = (Packet *)vertex;
    Command(packet, 0x01000404, 0, 0, 0x17000000);
    D_001CB44C++;
    packet++;
    if (((unsigned int)packet & 15) == 0) {
        state->current->write = packet;
        list = state->current;
        size = list->write - list->tag;
        *(unsigned short *)list->tag = size - 1;
        list->tag = list->write;
        list->write++;
    }
}
