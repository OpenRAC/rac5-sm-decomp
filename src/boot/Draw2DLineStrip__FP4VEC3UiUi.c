/* RAC5 role
 * Symbol: Draw2DLineStrip__FP4VEC3UiUi
 * Name: Draw2DLineStrip
 * Kind: recovered
 * Subsystem: Graphics / Immediate drawing
 * Confidence: high
 * Behavior: Appends a line strip in one colour to the current display list.
 *   It selects microcode 0, closes the open tag with a flush command, then
 *   writes a drawing tag for the lines, the colour once per point with its
 *   alpha halved, the points with a fixed depth and w = 1, and the command
 *   that starts the drawing. It ends with a second flush command.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. db_dlist and g_cntTag are the display list and its tag template,
 *   D_01F7794C is the running write pointer of the command words, and DrawPube
 *   calls it with a point count and one colour.
 * Scope: SCUS_976.15, BOOT 0x01E859E8, one placement
 */

/* USA boot 0x01E859E8, 1168 bytes. */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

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
extern unsigned int *D_01F7794C;

extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);

static inline void Command(unsigned int *out, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_01F7794C = out;
    *D_01F7794C = a;
    D_01F7794C++;
    *D_01F7794C = b;
    D_01F7794C++;
    *D_01F7794C = c;
    D_01F7794C++;
    *D_01F7794C = d;
}

static inline void Close(DisplayList *list)
{
    int size = list->write - list->tag;

    *(unsigned short *)list->tag = size - 1;
    list->tag = list->write;
    list->write++;
}

static inline void Flush(DisplayList *list)
{
    unsigned int *out;

    *list->tag = g_cntTag;
    out = list->write->word;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0x13000000;
    list->write++;
    *(unsigned short *)list->tag = 1;
    list->tag = list->write;
    list->write++;
}

void Draw2DLineStrip__FP4VEC3UiUi(VEC3 *points, unsigned int count, unsigned int color)
{
    unsigned int *out;
    unsigned int *colors;
    VEC4 *pos;
    unsigned int i;
    GifTag tag;
    DisplayState *state = &db_dlist;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0);
    Flush(state->current);
    tag.quad = 0;
    tag.bits.nloop = count - 1;
    tag.bits.eop = 1;
    tag.bits.pre = 1;
    tag.bits.prim = 0x14A;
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
    for (i = 0; i < count; i++)
        *colors++ = color;
    out = colors;
    Command(out, 0, 0, 0, (count << 16) | 0x6C008003);
    pos = (VEC4 *)(out + 4);
    for (i = 0; i < count; i++) {
        pos->x = points[i].x;
        pos->y = points[i].y;
        pos->z = 16777215.0f;
        pos->w = 1.0f;
        pos++;
    }
    out = (unsigned int *)pos;
    while ((unsigned int)out & 15)
        *out++ = 0;
    Command(out, 0x01000404, 0, 0, 0x17000000);
    D_01F7794C++;
    out += 4;
    state->current->write = (Packet *)out;
    Close(state->current);
    Flush(state->current);
}
