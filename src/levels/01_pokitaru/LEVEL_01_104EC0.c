/* RAC5 role
 * Symbol: func_104EC0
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
 * Evidence: DRAW_BeginUpdate resets D_0029C608 to the start of the context
 *   buffer and D_0029C618 to the entry list, func_098970 is the mesh
 *   allocator, and D_00210978 is indexed by four bits of the key like a
 *   per-format vertex size. Why each unit counts six vertices is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x104EC0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x104EC0 */
struct Slot104EC0 {
    char pad_00[0x0A];
    unsigned short h_0A;
};

extern int D_001F6474;
extern int D_00210978[];
extern int D_0029C608[];
extern int D_0029C610[];
extern struct Slot104EC0 *D_0029C618[];
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];

extern int func_098970(int a, int b, int c, int d, int e, int f, unsigned int g);

static __inline__ int Weighted(int amount, int key)
{
    return amount * D_00210978[(key >> 2) & 15];
}

void func_104EC0(int count, int size, int key)
{
    int amount = count * size;
    int total = amount * 6;
    int kind = 6;
    unsigned int i;
    int bit;
    int w;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if (D_001F6474 & bit) {
            if (key == D_0029C628[i] && D_0029C630[i] == 0 && kind == D_0029C638[i]) {
                D_0029C618[i]->h_0A += total;
            } else if (func_098970(D_0029C608[i], total, key, 6, 0, 0, i) == 0) {
                return;
            }
            w = Weighted(amount * 6, key);
            D_0029C628[i] = key;
            D_0029C630[i] = 0;
            D_0029C638[i] = kind;
            D_0029C608[i] += w;
            D_0029C610[i] -= w;
        }
    }
}
