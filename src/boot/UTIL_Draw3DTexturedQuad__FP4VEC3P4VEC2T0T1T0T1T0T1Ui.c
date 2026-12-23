/* RAC5 role
 * Symbol: UTIL_Draw3DTexturedQuad__FP4VEC3P4VEC2T0T1T0T1T0T1Ui
 * Name: UTIL_Draw3DTexturedQuad
 * Kind: recovered
 * Subsystem: Graphics / Immediate drawing
 * Confidence: high
 * Behavior: Selects vector unit program 3 and appends one packet to the
 *   current display list: a constant GIF tag, four texture coordinates
 *   extended with 1.0, the color repeated for the four corners, the four
 *   positions with w set to 1.0 and the start command. Corners are written in
 *   the order first, second, fourth, third. The alpha byte of the color is
 *   halved. Then closes the DMA tag and advances the list.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. SYSTEM_ActivateMicrocode__F13PS2_MICROCODE selects the program and
 *   g_cntTag is the tag template that the SYSTEM_ packet builders copy.
 *   D_01EF5800 holds the constant GIF tag; its fields were not decoded.
 * Scope: SCUS_976.15, BOOT 0x01E85E78, one placement
 */

/* USA boot 0x01E85E78, 948 bytes. */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y;
} VEC2;

typedef struct {
    float x, y, z, w;
} VEC4;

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
extern Packet D_01EF5800;
extern unsigned int *D_01F77950;

extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);

static inline void Command(Packet *packet, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_01F77950 = packet->word;
    *D_01F77950 = a;
    D_01F77950++;
    *D_01F77950 = b;
    D_01F77950++;
    *D_01F77950 = c;
    D_01F77950++;
    *D_01F77950 = d;
}

static inline void SetCoord(VEC3 *out, const VEC2 *coord)
{
    out->x = coord->x;
    out->y = coord->y;
    out->z = 1.0f;
}

static inline void SetPosition(VEC4 *out, const VEC3 *position)
{
    out->x = position->x;
    out->y = position->y;
    out->z = position->z;
    out->w = 1.0f;
}

void UTIL_Draw3DTexturedQuad__FP4VEC3P4VEC2T0T1T0T1T0T1Ui(VEC3 *p0, VEC2 *t0, VEC3 *p1, VEC2 *t1,
                                                         VEC3 *p2, VEC2 *t2, VEC3 *p3, VEC2 *t3,
                                                         unsigned int color)
{
    DisplayState *state = &db_dlist;
    DisplayList *list;
    int size;
    Packet *packet;
    VEC3 *coord;
    VEC4 *position;
    unsigned int *out;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(3);
    *state->current->tag = g_cntTag;
    packet = state->current->write;
    Command(packet, 0x01000404, 0, 0, 0x6C018000);
    packet++;
    *packet = D_01EF5800;
    packet++;
    Command(packet, 0x01000103, 0, 0, 0x68048001);
    packet++;
    coord = (VEC3 *)packet;
    SetCoord(coord, t0);
    coord++;
    SetCoord(coord, t1);
    coord++;
    SetCoord(coord, t3);
    coord++;
    SetCoord(coord, t2);
    coord++;
    packet = (Packet *)coord;
    Command(packet, 0x01000103, 0, 0, 0x6E048002);
    packet++;
    color = ((color >> 1) & 0x7F000000) | (color & 0xFFFFFF);
    out = packet->word;
    *out++ = color;
    *out++ = color;
    *out++ = color;
    *out++ = color;
    packet = (Packet *)out;
    Command(packet, 0, 0, 0, 0x6C048003);
    packet++;
    position = (VEC4 *)packet;
    SetPosition(position, p0);
    position++;
    SetPosition(position, p1);
    position++;
    SetPosition(position, p3);
    position++;
    SetPosition(position, p2);
    position++;
    packet = (Packet *)position;
    Command(packet, 0x01000404, 0x13000000, 0, 0x17000000);
    D_01F77950++;
    packet++;
    state->current->write = packet;
    list = state->current;
    size = list->write - list->tag;
    *(unsigned short *)list->tag = size - 1;
    list->tag = list->write;
    list->write++;
}
