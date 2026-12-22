/* RAC5 role
 * Symbol: func_085890
 * Name: DrawColoredVertexRun
 * Kind: descriptive
 * Subsystem: Rendering / Display list
 * Confidence: high
 * Behavior: Appends one strip of up to 60 vertices with a single color to
 *   the current display list; a longer run is split by two recursive calls
 *   that share two vertices. It selects no texture and microcode 0, writes the
 *   depth into every vertex, then adds a primitive tag, the colors with the
 *   alpha halved, the positions and a padding to 16 bytes. It then writes the
 *   end code and closes the packet by storing its size in the tag. Returns
 *   nothing.
 * Evidence: g_cntTag, db_dlist and the texture state call are named imports,
 *   and the codes 0x6C018000, 0x6E008002 and 0x68008003 are vector unpack
 *   codes with the vertex count in bits 16 to 23. When D_0014B528 is set and
 *   the alpha byte is 0xFF the primitive uses edge antialiasing (bit 7) in
 *   place of alpha blending (bit 6); that D_0014B528 is an antialiasing switch
 *   is inferred from this use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x085890, LEVEL_21.REL + 0x085890; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x085890 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    unsigned int word[4];
} Packet;

typedef union {
    u128 all;
    Packet packet;
    struct {
        unsigned long count : 15;
        unsigned long end : 1;
        unsigned long pad : 30;
        unsigned long use_primitive : 1;
        unsigned long primitive : 11;
        unsigned long format : 2;
        unsigned long registers : 4;
        unsigned long names;
    } bits;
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

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern DisplayState db_dlist;
extern Packet g_cntTag;
extern unsigned int *D_001CB454;
extern unsigned char D_0014B528;

extern int func_082600(int microcode);
extern void SetTextureState(DisplayList *list, int a, unsigned long b, unsigned long c, unsigned long d, unsigned long e) __asm__("dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl");
extern void *memcpy(void *out, const void *in, unsigned int size);

static __inline__ void Command(unsigned int *next, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    D_001CB454 = next;
    *D_001CB454 = a;
    D_001CB454++;
    *D_001CB454 = b;
    D_001CB454++;
    *D_001CB454 = c;
    D_001CB454++;
    *D_001CB454 = d;
}

static __inline__ void Close(DisplayList *list)
{
    int size = list->write - list->tag;

    *(unsigned short *)list->tag = size - 1;
    list->tag = list->write;
    list->write++;
}

void func_085890(unsigned int count, Vec3 *vertices, unsigned int color, unsigned int depth)
{
    DisplayState *state;
    unsigned int *next;
    unsigned int *colors;
    unsigned long antialias;
    unsigned long blend;
    unsigned int i;
    unsigned int j;
    GifTag tag;

    antialias = 0;
    blend = 1;
    if (count > 60) {
        func_085890(60, vertices, color, depth);
        func_085890(count - 58, vertices + 58, color, depth);
        return;
    }
    state = &db_dlist;
    SetTextureState(state->current, 1, 0, 1, 0x44, 0x7F00000000UL);
    func_082600(0);
    if (D_0014B528 != 0 && (color & 0xFF000000) == 0xFF000000) {
        blend = 0;
        antialias = 1;
    }
    tag.all = 0;
    tag.bits.count = count;
    tag.bits.end = 1;
    tag.bits.use_primitive = 1;
    tag.bits.primitive = 0xC | (blend << 6) | (antialias << 7) | 0x100;
    tag.bits.registers = 3;
    tag.bits.names = 0x413;
    for (i = 0; i < count; i++) {
        vertices[i].z = (float)depth;
    }
    *state->current->tag = g_cntTag;
    next = state->current->write->word;
    Command(next, 0x01000404, 0, 0, 0x6C018000);
    next += 4;
    *(Packet *)next = tag.packet;
    next += 4;
    Command(next, 0x01000103, 0, 0, (count << 16) | 0x6E008002);
    next += 4;
    color = ((color >> 1) & 0x7F000000) | (color & 0xFFFFFF);
    colors = next;
    for (j = 0; j < count; j++) {
        *colors++ = color;
    }
    next = colors;
    Command(next, 0, 0, 0, (count << 16) | 0x68008003);
    next += 4;
    memcpy(next, vertices, count * 12);
    next += count * 3;
    while ((unsigned int)next & 0xF) {
        *next++ = 0;
    }
    Command(next, 0x01000404, 0, 0, 0x17000000);
    next += 4;
    D_001CB454++;
    state->current->write = (Packet *)next;
    Close(state->current);
}
