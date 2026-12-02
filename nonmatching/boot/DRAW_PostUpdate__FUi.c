/* USA boot mesh sort and layer prefixes. The isolated link is 476 of 484
 * bytes with its first difference at +0x44. Revisit the original signed
 * element-count calculation and cursor liveness through the prefix loop. */
typedef struct DrawSortMesh {
    unsigned int key;
    unsigned char opaque_4[16];
} DrawSortMesh;

typedef struct DrawSortContext {
    unsigned char opaque_0[0x28];
    DrawSortMesh *mesh_base;
    int mesh_count;
    int mesh_capacity;
    unsigned short layers[33];
    unsigned char opaque_76[0x1704 - 0x76];
    unsigned char material_flags;
    unsigned char mode_flags;
    unsigned char opaque_1706[6];
} DrawSortContext;

typedef struct DrawSortMaterialMode {
    unsigned int first;
    unsigned int second;
} DrawSortMaterialMode;

typedef char DrawSortContext_size[sizeof(DrawSortContext) == 0x170C ? 1 : -1];
typedef char DrawSortMesh_size[sizeof(DrawSortMesh) == 20 ? 1 : -1];

extern DrawSortContext D_01F67E50[];
extern DrawSortMesh *g_draw_currentMesh[];
extern const DrawSortMaterialMode D_01F1E838[];
extern void func_01E790B0(unsigned int context);
extern int func_01E78FC8(const void *left, const void *right);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));

void DRAW_PostUpdate__FUi(unsigned int index)
{
    int mesh;
    int mesh_count;
    int layer;
    unsigned int material_flags;
    unsigned int mode_flags;
    int mesh_bytes;

    func_01E790B0(index);
    /* The current address is one record before mesh_base before any append. */
    mesh_bytes = (int)((unsigned int)g_draw_currentMesh[index]
                       - (unsigned int)D_01F67E50[index].mesh_base);
    D_01F67E50[index].mesh_count = mesh_bytes / (int)sizeof(DrawSortMesh) + 1;
    qsort(D_01F67E50[index].mesh_base, D_01F67E50[index].mesh_count, sizeof(DrawSortMesh),
          func_01E78FC8);

    mesh_count = D_01F67E50[index].mesh_count;
    mesh = 0;
    material_flags = 0;
    mode_flags = 0;
    layer = 0;
    for (; mesh < mesh_count; ++mesh) {
        unsigned int key = D_01F67E50[index].mesh_base[mesh].key;
        int mesh_layer = key >> 27;
        if ((unsigned int)(mesh_layer - 20) < 4) {
            unsigned int mode = (key >> 10) & 3;
            if (mode != 2) {
                const unsigned char *first_mode = (const unsigned char *)&D_01F1E838;
                const unsigned char *second_mode = first_mode + sizeof(unsigned int);
                unsigned int offset = ((key >> 6) & 15) * sizeof(DrawSortMaterialMode);
                unsigned int first = *(const unsigned int *)(first_mode + offset);
                unsigned int second = *(const unsigned int *)(second_mode + offset);
                material_flags |= (first - 1 >= 2) | (second >= 2);
            }
            mode_flags |= mode;
        }
        while (layer <= mesh_layer)
            D_01F67E50[index].layers[layer++] = mesh;
    }

    D_01F67E50[index].mode_flags = mode_flags != 0;
    D_01F67E50[index].material_flags = material_flags != 0;
    while (layer < 33)
        D_01F67E50[index].layers[layer++] = mesh;
}
