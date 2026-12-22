/* RAC5 role
 * Symbol: func_105098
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
 * Evidence: DRAW_BeginUpdate resets D_002A5A08 to the start of the context
 *   buffer and D_002A5A18 to the entry list, func_098E38 is the mesh
 *   allocator, and D_002198F8 is indexed by four bits of the key like a
 *   per-format vertex size. Why each unit counts six vertices is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x105098; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x105098 */
struct Slot104EC0 {
    char pad_00[0x0A];
    unsigned short h_0A;
};

extern int D_001FF474;
extern int D_002198F8[];
extern int D_002A5A08[];
extern int D_002A5A10[];
extern struct Slot104EC0 *D_002A5A18[];
extern int D_002A5A28[];
extern int D_002A5A30[];
extern int D_002A5A38[];

extern int func_098E38(int a, int b, int c, int d, int e, int f, unsigned int g);

static __inline__ int Weighted(int amount, int key)
{
    return amount * D_002198F8[(key >> 2) & 15];
}

void func_105098(int count, int size, int key)
{
    int amount = count * size;
    int total = amount * 6;
    int kind = 6;
    unsigned int i;
    int bit;
    int w;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if (D_001FF474 & bit) {
            if (key == D_002A5A28[i] && D_002A5A30[i] == 0 && kind == D_002A5A38[i]) {
                D_002A5A18[i]->h_0A += total;
            } else if (func_098E38(D_002A5A08[i], total, key, 6, 0, 0, i) == 0) {
                return;
            }
            w = Weighted(amount * 6, key);
            D_002A5A28[i] = key;
            D_002A5A30[i] = 0;
            D_002A5A38[i] = kind;
            D_002A5A08[i] += w;
            D_002A5A10[i] -= w;
        }
    }
}
