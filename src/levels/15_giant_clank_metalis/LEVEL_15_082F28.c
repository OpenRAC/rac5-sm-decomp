/* RAC5 role
 * Symbol: func_082F28
 * Name: UTIL_Draw3DTexturedQuad
 * Kind: descriptive
 * Subsystem: Graphics / Display lists
 * Confidence: high
 * Behavior: Appends one textured quad with a single colour to the current
 *   display list. It selects microcode 3, starts a new counted tag and writes
 *   five groups of commands: a fixed mode packet, four texture coordinates
 *   with a third component of one, the colour four times, four vertices with a
 *   fourth component of one, and the command that starts the drawing. The
 *   alpha of the colour is halved first. The last two vertices are written in
 *   swapped order. At the end the tag receives the size of the packet and the
 *   list moves on to a new tag.
 * Evidence: func_082600 is the SYSTEM_ActivateMicrocode, db_dlist and
 *   g_cntTag are named by the display list functions, and D_001B7010 is the
 *   running write pointer of the command words. The boot carries the same
 *   function under the symbol UTIL_Draw3DTexturedQuad.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x082F28, LEVEL_21.REL + 0x082F28; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x082F28 */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned int word[4];
} Packet;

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
extern Packet D_0014B500;
extern unsigned int *D_001B7010;

extern int func_082600(int microcode);

static inline void Command(Packet *packet, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_001B7010 = packet->word;
    *D_001B7010 = a;
    D_001B7010++;
    *D_001B7010 = b;
    D_001B7010++;
    *D_001B7010 = c;
    D_001B7010++;
    *D_001B7010 = d;
}

static inline void SetCoord(Vec3 *out, const Vec2 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = 1.0f;
}

static inline void SetVertex(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

void func_082F28(const Vec3 *vertex0, const Vec2 *coord0, const Vec3 *vertex1, const Vec2 *coord1,
                 const Vec3 *vertex3, const Vec2 *coord3, const Vec3 *vertex2, const Vec2 *coord2, unsigned int color)
{
    DisplayState *state = &db_dlist;
    DisplayList *list;
    int size;
    Packet *packet;
    Vec3 *coord;
    Vec4 *vertex;

    func_082600(3);
    *state->current->tag = g_cntTag;
    packet = state->current->write;
    color = ((color >> 1) & 0x7F000000) | (color & 0xFFFFFF);
    Command(packet, 0x01000404, 0, 0, 0x6C018000);
    packet++;
    *packet = D_0014B500;
    packet++;
    Command(packet, 0x01000103, 0, 0, 0x68048001);
    packet++;
    coord = (Vec3 *)packet;
    SetCoord(coord, coord0);
    coord++;
    SetCoord(coord, coord1);
    coord++;
    SetCoord(coord, coord2);
    coord++;
    SetCoord(coord, coord3);
    coord++;
    packet = (Packet *)coord;
    Command(packet, 0x01000103, 0, 0, 0x6E048002);
    packet[1].word[0] = color;
    packet[1].word[1] = color;
    packet[1].word[2] = color;
    packet[1].word[3] = color;
    Command(packet + 2, 0, 0, 0, 0x6C048003);
    packet += 3;
    vertex = (Vec4 *)packet;
    SetVertex(vertex, vertex0);
    vertex++;
    SetVertex(vertex, vertex1);
    vertex++;
    SetVertex(vertex, vertex2);
    vertex++;
    SetVertex(vertex, vertex3);
    vertex++;
    packet = (Packet *)vertex;
    Command(packet, 0x01000404, 0x13000000, 0, 0x17000000);
    D_001B7010++;
    packet++;
    state->current->write = packet;
    list = state->current;
    size = list->write - list->tag;
    *(unsigned short *)list->tag = size - 1;
    list->tag = list->write;
    list->write++;
}
