/* USA boot 0x01E780C8, 480 bytes.
 * Measured 12 December 2026: all 480 body bytes are exact with the pinned compiler, -fno-builtin
 * and the GNU assembler; each relocated symbol resolves to one retail
 * address. Rebuilt tools; unaccepted witness.
 */
typedef struct DrawMesh {
    unsigned char opaque[20];
} DrawMesh;

typedef struct DrawNode {
    struct DrawNode *next;
    unsigned char payload[8];
} DrawNode;

typedef struct DrawInitContext {
    unsigned char *vertex_buffers[2];
    int vertex_space;
    unsigned char *packet_buffers[2];
    int packet_space;
    unsigned char opaque_18[8];
    unsigned int packet_cursor;
    unsigned int vertex_cursor;
    DrawMesh *mesh_base;
    int mesh_count;
    int mesh_capacity;
    unsigned char opaque_34[0x42];
    unsigned char locked;
    unsigned char opaque_77[0xC44 - 0x77];
    DrawNode nodes[32];
    DrawNode *free_node;
    unsigned char table[0x100];
    unsigned char opaque_ec8[0x844];
} DrawInitContext;

typedef char DrawInitContext_size[sizeof(DrawInitContext) == 0x170C ? 1 : -1];

extern DrawInitContext D_01F67E50[];
extern DrawMesh *g_draw_endMesh[];
extern char D_01F1E7C8[];
extern void *MEM_malloc_uncached__FUi12MEMAssetTypePcUi(unsigned int size,
                                                      int asset_type,
                                                      char *file,
                                                      unsigned int line);
extern void *MEM_memalign__FUiUi12MEMAssetTypePcUi(unsigned int alignment,
                                                 unsigned int size,
                                                 int asset_type, char *file,
                                                 unsigned int line);
extern void *memset(void *buffer, int value, unsigned int size);
extern void func_01E782A8(void);
extern void DRAW_Reset__Fv(void);

static __inline__ void draw_initialize_nodes(DrawNode **head, DrawNode *first)
{
    DrawNode *last = first + 31;
    DrawNode *node = first;

    while (node != last) {
        node->next = node + 1;
        ++node;
    }
    first[31].next = 0;
    *head = first;
}

void DRAW_PostInit__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 1; ++i) {
        if (D_01F67E50[i].vertex_space > 0) {
            D_01F67E50[i].vertex_buffers[0] =
                MEM_malloc_uncached__FUi12MEMAssetTypePcUi(
                    2U * D_01F67E50[i].vertex_space, 0x11, D_01F1E7C8, 0x416);
            D_01F67E50[i].vertex_buffers[1] =
                D_01F67E50[i].vertex_buffers[0] + D_01F67E50[i].vertex_space;
            D_01F67E50[i].vertex_cursor = 0;
            D_01F67E50[i].packet_buffers[0] =
                MEM_malloc_uncached__FUi12MEMAssetTypePcUi(
                    2U * D_01F67E50[i].packet_space, 0x11, D_01F1E7C8, 0x41A);
            D_01F67E50[i].packet_buffers[1] =
                D_01F67E50[i].packet_buffers[0] + D_01F67E50[i].packet_space;
            D_01F67E50[i].packet_cursor = 0;
            D_01F67E50[i].mesh_base = MEM_memalign__FUiUi12MEMAssetTypePcUi(
                16, D_01F67E50[i].mesh_capacity * sizeof(DrawMesh), 0,
                D_01F1E7C8, 0x41E);
            g_draw_endMesh[i] = D_01F67E50[i].mesh_base + D_01F67E50[i].mesh_capacity;

            draw_initialize_nodes(&D_01F67E50[i].free_node, D_01F67E50[i].nodes);
            memset(D_01F67E50[i].table, 0, sizeof(D_01F67E50[i].table));
        }
        D_01F67E50[i].locked = 1;
    }

    func_01E782A8();
    DRAW_Reset__Fv();
}
