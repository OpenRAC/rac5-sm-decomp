/* RAC5 role
 * Symbol: DRAW_PostUpdate__FUi
 * Name: DRAW_PostUpdate
 * Kind: recovered
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Finishes the mesh list of one draw context: counts the queued
 *   meshes, sorts them by key, and stores for each of the 33 layer slots how
 *   many meshes come before it. For meshes in layers 20 to 23 it also records
 *   whether any uses a material mode that needs the first or second extra
 *   pass, and whether any mode bits are set.
 * Evidence: The boot symbol table names this address.
 *   DRAW_Render__F10DRAW_LayerT0Ui reads the same layer counts at offset 0x34
 *   as running totals and uses a second mode for layers 20 to 23. The meaning
 *   of the entries in D_01F1E838 and of the two result flags at 0x1704 and
 *   0x1705 is inferred from their use here only.
 * Scope: SCUS_976.15, BOOT 0x01E79198, one placement
 */

/* USA boot 0x01E79198, 484 bytes. */
typedef struct DrawMesh {
    unsigned int key;
    unsigned char opaque_4[16];
} DrawMesh;

typedef struct DrawContext {
    unsigned char opaque_0[0x28];
    DrawMesh *meshes;
    int mesh_count;
    int mesh_capacity;
    unsigned short layers[33];
    unsigned char opaque_76[0x1704 - 0x76];
    unsigned char material_flags;
    unsigned char mode_flags;
    unsigned char opaque_1706[6];
} DrawContext;

typedef struct DrawMaterialMode {
    unsigned int first;
    unsigned int second;
} DrawMaterialMode;

extern DrawContext D_01F67E50[];
extern DrawMesh *g_draw_currentMesh[];
extern const DrawMaterialMode D_01F1E838[];
extern void func_01E790B0(unsigned int context);
extern int func_01E78FC8(const void *left, const void *right);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));

static inline int NeedsFirst(int mode)
{
    return D_01F1E838[mode].first != 1 && D_01F1E838[mode].first != 2;
}

static inline int NeedsSecond(int mode)
{
    return D_01F1E838[mode].second != 0 && D_01F1E838[mode].second != 1;
}

void DRAW_PostUpdate__FUi(unsigned int context)
{
    int count;
    int sorted;
    int material_flags;
    int mode_flags;
    int layer;
    int i;

    func_01E790B0(context);
    D_01F67E50[context].mesh_count = g_draw_currentMesh[context] - D_01F67E50[context].meshes + 1;
    qsort(D_01F67E50[context].meshes, D_01F67E50[context].mesh_count, sizeof(DrawMesh), func_01E78FC8);

    count = D_01F67E50[context].mesh_count;
    sorted = 0;
    material_flags = 0;
    mode_flags = 0;
    layer = 0;
    for (i = 0; i < count; i = sorted) {
        unsigned int key = D_01F67E50[context].meshes[i].key;
        int mesh_layer = key >> 27;

        if (mesh_layer >= 20 && mesh_layer <= 23) {
            int mode = (key >> 10) & 3;

            if (mode != 2)
                material_flags |= NeedsFirst((key >> 6) & 15) | NeedsSecond((key >> 6) & 15);
            mode_flags |= mode;
        }
        for (; layer <= mesh_layer; layer++)
            D_01F67E50[context].layers[layer] = sorted;
        sorted = i + 1;
    }

    D_01F67E50[context].material_flags = material_flags != 0;
    D_01F67E50[context].mode_flags = mode_flags != 0;
    for (; layer < 33; layer++)
        D_01F67E50[context].layers[layer] = sorted;
}
