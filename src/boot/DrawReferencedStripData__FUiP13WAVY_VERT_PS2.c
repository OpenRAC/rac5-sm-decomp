/* RAC5 role
 * Symbol: DrawReferencedStripData__FUiP13WAVY_VERT_PS2
 * Name: DrawReferencedStripData
 * Kind: recovered
 * Subsystem: Renderer / Wavy surfaces
 * Confidence: high
 * Behavior: Sends a triangle strip of wavy-surface vertices to the vector
 *   unit. A strip longer than 40 vertices first draws its remainder with a
 *   call to itself, two vertices overlapping. The function then writes a
 *   primitive tag, an unpack code with a DMA reference to the vertices and the
 *   program start code into the display list.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. SYSTEM_ActivateMicrocode selects program 11, display_list_current
 *   is the list, g_cntTag starts each chain block. The vertex layout beyond
 *   its size of 48 bytes is not known.
 * Scope: SCUS_976.15, BOOT 0x01E7F500, one placement
 */

/* USA boot 0x01E7F500, 752 bytes. */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

typedef struct {
    float data[12];
} WAVY_VERT_PS2;

typedef struct {
    unsigned int word[4];
} Tag;

typedef union {
    u128 all;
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
} Quadword;

typedef struct {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

extern DisplayList *display_list_current;
extern Tag g_cntTag;
extern struct {
    unsigned int *next;
} D_01F70AC0;

extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);

static inline void AddCommand(char *next)
{
    unsigned int *word = (unsigned int *)next;

    D_01F70AC0.next = word;
    *D_01F70AC0.next = 0x01000404;
    *++D_01F70AC0.next = 0;
    *++D_01F70AC0.next = 0;
}

static inline void Close(DisplayList *list)
{
    int size = (list->next - list->tag) >> 4;

    *(unsigned short *)list->tag = size - 1;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void AddReference(DisplayList *list, void *data, unsigned int count, unsigned int nop)
{
    u128 *tag = (u128 *)list->tag;

    *tag = qpack(nop, nop, (unsigned int)data, 0x30000000 | count);
}

void DrawReferencedStripData__FUiP13WAVY_VERT_PS2(unsigned int count, WAVY_VERT_PS2 *vertices)
{
    Quadword work;
    DisplayList *list = display_list_current;
    unsigned int batch = count;
    unsigned int nop = 0;
    char *next;

    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(11);
    if (batch > 40) {
        batch = 40;
        DrawReferencedStripData__FUiP13WAVY_VERT_PS2(count - 38, vertices + 38);
    }
    work.all = 0;
    work.bits.count = batch;
    work.bits.end = 1;
    work.bits.use_primitive = 1;
    work.bits.primitive = 0x15C;
    work.bits.registers = 3;
    work.bits.names = 0x413;
    *(Tag *)list->tag = g_cntTag;
    next = list->next;
    AddCommand(next);
    *++D_01F70AC0.next = 0x6C018000;
    next += 0x10;
    *(Tag *)next = *(Tag *)&work;
    next += 0x10;
    AddCommand(next);
    *++D_01F70AC0.next = batch * 3 << 16 | 0x6C008001;
    next += 0x10;
    list->next = next;
    Close(list);
    AddReference(list, vertices, batch * 3, nop);
    list->tag = list->next;
    list->next += 0x10;
    *(Tag *)list->tag = g_cntTag;
    next = list->next;
    AddCommand(next);
    *++D_01F70AC0.next = 0x17000000;
    next += 0x10;
    D_01F70AC0.next++;
    list->next = next;
    Close(list);
}
