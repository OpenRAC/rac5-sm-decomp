/* RAC5 role
 * Symbol: func_10B070
 * Name: AppendMeshVertices
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: medium
 * Behavior: Adds count * size * 6 vertices of the given format key to the
 *   draw list of every enabled context. When the last mesh entry already has
 *   the same key, no state and kind 6 its vertex count grows; otherwise a new
 *   mesh entry is allocated and the function stops if that fails. The write
 *   cursor then moves forward and the remaining space shrinks by the vertex
 *   count times the size of one vertex.
 * Evidence: DRAW_BeginUpdate resets D_002B3B08 to the start of the context
 *   buffer and D_002B3B18 to the entry list, func_09F040 is the mesh
 *   allocator, and D_002258F8 is indexed by four bits of the key like a
 *   per-format vertex size. Why each unit counts six vertices is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x10B070; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x10B070 */
struct Slot104EC0 {
    char pad_00[0x0A];
    unsigned short h_0A;
};

extern int D_0020B434;
extern int D_002258F8[];
extern int D_002B3B08[];
extern int D_002B3B10[];
extern struct Slot104EC0 *D_002B3B18[];
extern int D_002B3B28[];
extern int D_002B3B30[];
extern int D_002B3B38[];

extern int func_09F040(int a, int b, int c, int d, int e, int f, unsigned int g);

static __inline__ int Weighted(int amount, int key)
{
    return amount * D_002258F8[(key >> 2) & 15];
}

void func_10B070(int count, int size, int key)
{
    int amount = count * size;
    int total = amount * 6;
    int kind = 6;
    unsigned int i;
    int bit;
    int w;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if (D_0020B434 & bit) {
            if (key == D_002B3B28[i] && D_002B3B30[i] == 0 && kind == D_002B3B38[i]) {
                D_002B3B18[i]->h_0A += total;
            } else if (func_09F040(D_002B3B08[i], total, key, 6, 0, 0, i) == 0) {
                return;
            }
            w = Weighted(amount * 6, key);
            D_002B3B28[i] = key;
            D_002B3B30[i] = 0;
            D_002B3B38[i] = kind;
            D_002B3B08[i] += w;
            D_002B3B10[i] -= w;
        }
    }
}
