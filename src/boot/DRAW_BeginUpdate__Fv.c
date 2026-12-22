/* RAC5 role
 * Symbol: DRAW_BeginUpdate__Fv
 * Name: DRAW_BeginUpdate
 * Kind: recovered
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Starts a draw frame for the single draw context: switches its
 *   vertex buffer, resets the vertex, mesh, material and pre-render cursors,
 *   rebuilds its free list of 32 nodes and clears its 256-byte table.
 * Evidence: The boot symbol table names this address. DRAW_Init__Fv and
 *   DRAW_ReserveMemory__Fiii use the same 0x170C-byte contexts. The material
 *   word is reset to all ones, an unsigned value.
 * Scope: SCUS_976.15, BOOT 0x01E78860, one placement
 */

/* USA boot 0x01E78860, 420 bytes. Adapted from the accepted
 * src/levels/01_pokitaru/DRAW_BeginUpdate__Fv_LEVEL_01.c with the boot
 * addresses.
 */
typedef struct DrawBeginNode {
    struct DrawBeginNode *next;
    unsigned char unknown_4[8];
} DrawBeginNode;

typedef struct DrawBeginContext {
    unsigned char *buf[2];
    int vertexSpace;
    char pad0C[0x18];
    unsigned int toggle;
    unsigned char *meshEnd;
    int f2C;
    char pad30[0xC10];
    int fC40;
    DrawBeginNode nodes[32];
    DrawBeginNode *head;
    char table[0x100];
    char tail[0x844];
} DrawBeginContext;

typedef char DrawBeginNode_size[sizeof(DrawBeginNode) == 0xC ? 1 : -1];
typedef char DrawBeginContext_size[sizeof(DrawBeginContext) == 0x170C ? 1 : -1];

extern DrawBeginContext D_01F67E50[];
extern unsigned char *g_draw_vertTail[1];
extern int g_draw_vertSpace[1];
extern unsigned char *g_draw_currentMesh[1];
extern unsigned int g_draw_currentMaterial[1];
extern int g_draw_preRenderContextSpace[1];
extern char *g_draw_preRenderContextTail[1];
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void draw_begin_init_nodes(DrawBeginNode **headp, DrawBeginNode *first)
{
    DrawBeginNode *n;
    DrawBeginNode *last;

    last = first + 31;
    n = first;
    while (n != last) {
        n->next = n + 1;
        n++;
    }
    first[31].next = 0;
    *headp = first;
}

void DRAW_BeginUpdate__Fv(void)
{
    unsigned int i;
    char *table;

    for (i = 0; i < 1; i++) {
        D_01F67E50[i].toggle ^= 1;
        g_draw_currentMesh[i] = D_01F67E50[i].meshEnd - 0x14;
        g_draw_vertTail[i] = D_01F67E50[i].buf[D_01F67E50[i].toggle];
        g_draw_vertSpace[i] = D_01F67E50[i].vertexSpace;
        D_01F67E50[i].f2C = 0;
        g_draw_currentMaterial[i] = 0xFFFFFFFFu;
        g_draw_preRenderContextSpace[i] = 0x800;
        D_01F67E50[i].fC40 = 0;
        g_draw_preRenderContextTail[i] = D_01F67E50[i].tail;
        draw_begin_init_nodes(&D_01F67E50[i].head, D_01F67E50[i].nodes);
        table = D_01F67E50[i].table;
        memset(table, 0, 0x100);
    }
}
