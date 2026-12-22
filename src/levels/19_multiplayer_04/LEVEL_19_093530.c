/* RAC5 role
 * Symbol: func_093530
 * Name: DrawColoredVertexRun
 * Kind: descriptive
 * Subsystem: Graphics / Display lists
 * Confidence: high
 * Behavior: Appends a connected run of coloured vertices to the current
 *   display list. Runs of fewer than three vertices are ignored, and runs of
 *   more than sixty are split into a packet of sixty and a second call that
 *   starts two vertices earlier. It selects microcode 0, builds the drawing
 *   tag with blending, or with antialiasing instead when D_001A59F8 is set and
 *   the first vertex is fully opaque, and overwrites the depth of every vertex
 *   with the given one. The packet holds the tag, the colours with halved
 *   alpha and the positions, both padded to sixteen bytes, and the command
 *   that starts the drawing.
 * Evidence: The colours, positions and command words follow the same layout
 *   as the neighbours that use db_dlist and g_cntTag, and D_0026B0E0 is the
 *   running write pointer of the command words. The overlap of two vertices
 *   shows that the vertices form a strip or a fan; which of the two is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x093530; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x093530 */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned int color;
    Vec3 pos;
} Vertex;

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
extern unsigned char D_001A59F8;
extern unsigned int *D_0026B0E0;

extern int func_0907F8(int microcode);

static inline void Command(unsigned int *out, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_0026B0E0 = out;
    *D_0026B0E0 = a;
    D_0026B0E0++;
    *D_0026B0E0 = b;
    D_0026B0E0++;
    *D_0026B0E0 = c;
    D_0026B0E0++;
    *D_0026B0E0 = d;
}

static inline unsigned int PackColor(unsigned int color)
{
    return ((color >> 1) & 0x7F000000) | (color & 0xFFFFFF);
}

void func_093530(unsigned int count, Vertex *vertices, unsigned int depth)
{
    unsigned int antialias = 0;
    unsigned int blend = 1;
    DisplayState *state;
    DisplayList *list;
    int size;
    unsigned int *out;
    unsigned int *colors;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    Vec3 *pos;
    GifTag tag;

    if (vertices == 0 || count < 3)
        return;
    if (count > 60) {
        count -= 58;
        func_093530(60, vertices, depth);
        func_093530(count, vertices + 58, depth);
        return;
    }
    state = &db_dlist;
    func_0907F8(0);
    if (D_001A59F8 != 0 && (vertices->color & 0xFF000000) == 0xFF000000) {
        blend = 0;
        antialias = 1;
    }
    tag.quad = 0;
    tag.bits.nloop = count;
    tag.bits.eop = 1;
    tag.bits.pre = 1;
    tag.bits.prim = 12 | ((unsigned long)blend << 6) | ((unsigned long)antialias << 7) | 0x100;
    tag.bits.nreg = 3;
    tag.bits.regs = 0x413;
    for (i = 0; i < count; i++)
        vertices[i].pos.z = (float)depth;
    *state->current->tag = g_cntTag;
    out = state->current->write->word;
    Command(out, 0x01000404, 0, 0, 0x6C018000);
    out += 4;
    *(Packet *)out = tag.packet;
    out += 4;
    Command(out, 0x01000103, 0, 0, (count << 16) | 0x6E008002);
    colors = out + 4;
    for (j = 0; j < count; j++)
        *colors++ = PackColor(vertices[j].color);
    out = colors;
    while ((unsigned int)out & 15)
        *out++ = 0;
    Command(out, 0, 0, 0, (count << 16) | 0x68008003);
    pos = (Vec3 *)(out + 4);
    for (k = 0; k < count; k++)
        *pos++ = vertices[k].pos;
    out = (unsigned int *)pos;
    while ((unsigned int)out & 15)
        *out++ = 0;
    Command(out, 0x01000404, 0, 0, 0x17000000);
    D_0026B0E0++;
    out += 4;
    state->current->write = (Packet *)out;
    list = state->current;
    size = list->write - list->tag;
    *(unsigned short *)list->tag = size - 1;
    list->tag = list->write;
    list->write++;
}
