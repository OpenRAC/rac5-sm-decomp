/* RAC5 role
 * Symbol: func_0D0598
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
 * Evidence: DRAW_BeginUpdate resets D_001B4648 to the start of the context
 *   buffer and D_001B4658 to the entry list, func_07C908 is the mesh
 *   allocator, and D_001650F8 is indexed by four bits of the key like a
 *   per-format vertex size. Why each unit counts six vertices is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D0598; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0D0598 */
struct Slot104EC0 {
    char pad_00[0x0A];
    unsigned short h_0A;
};

extern int D_0014B0F4;
extern int D_001650F8[];
extern int D_001B4648[];
extern int D_001B4650[];
extern struct Slot104EC0 *D_001B4658[];
extern int D_001B4668[];
extern int D_001B4670[];
extern int D_001B4678[];

extern int func_07C908(int a, int b, int c, int d, int e, int f, unsigned int g);

static __inline__ int Weighted(int amount, int key)
{
    return amount * D_001650F8[(key >> 2) & 15];
}

void func_0D0598(int count, int size, int key)
{
    int amount = count * size;
    int total = amount * 6;
    int kind = 6;
    unsigned int i;
    int bit;
    int w;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if (D_0014B0F4 & bit) {
            if (key == D_001B4668[i] && D_001B4670[i] == 0 && kind == D_001B4678[i]) {
                D_001B4658[i]->h_0A += total;
            } else if (func_07C908(D_001B4648[i], total, key, 6, 0, 0, i) == 0) {
                return;
            }
            w = Weighted(amount * 6, key);
            D_001B4668[i] = key;
            D_001B4670[i] = 0;
            D_001B4678[i] = kind;
            D_001B4648[i] += w;
            D_001B4650[i] -= w;
        }
    }
}
