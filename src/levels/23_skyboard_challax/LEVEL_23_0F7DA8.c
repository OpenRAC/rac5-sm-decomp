/* RAC5 role
 * Symbol: func_0F7DA8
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
 * Evidence: DRAW_BeginUpdate resets D_0026DA48 to the start of the context
 *   buffer and D_0026DA58 to the entry list, func_08E2F8 is the mesh
 *   allocator, and D_001E3AF8 is indexed by four bits of the key like a
 *   per-format vertex size. Why each unit counts six vertices is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0F7DA8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0F7DA8 */
struct Slot104EC0 {
    char pad_00[0x0A];
    unsigned short h_0A;
};

extern int D_001C9874;
extern int D_001E3AF8[];
extern int D_0026DA48[];
extern int D_0026DA50[];
extern struct Slot104EC0 *D_0026DA58[];
extern int D_0026DA68[];
extern int D_0026DA70[];
extern int D_0026DA78[];

extern int func_08E2F8(int a, int b, int c, int d, int e, int f, unsigned int g);

static __inline__ int Weighted(int amount, int key)
{
    return amount * D_001E3AF8[(key >> 2) & 15];
}

void func_0F7DA8(int count, int size, int key)
{
    int amount = count * size;
    int total = amount * 6;
    int kind = 6;
    unsigned int i;
    int bit;
    int w;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if (D_001C9874 & bit) {
            if (key == D_0026DA68[i] && D_0026DA70[i] == 0 && kind == D_0026DA78[i]) {
                D_0026DA58[i]->h_0A += total;
            } else if (func_08E2F8(D_0026DA48[i], total, key, 6, 0, 0, i) == 0) {
                return;
            }
            w = Weighted(amount * 6, key);
            D_0026DA68[i] = key;
            D_0026DA70[i] = 0;
            D_0026DA78[i] = kind;
            D_0026DA48[i] += w;
            D_0026DA50[i] -= w;
        }
    }
}
