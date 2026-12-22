/* RAC5 role
 * Symbol: func_115B48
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
 * Evidence: DRAW_BeginUpdate resets D_002EB888 to the start of the context
 *   buffer and D_002EB898 to the entry list, func_0A0A10 is the mesh
 *   allocator, and D_0025A5F8 is indexed by four bits of the key like a
 *   per-format vertex size. Why each unit counts six vertices is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x115B48; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x115B48 */
struct Slot104EC0 {
    char pad_00[0x0A];
    unsigned short h_0A;
};

extern int D_0023F334;
extern int D_0025A5F8[];
extern int D_002EB888[];
extern int D_002EB890[];
extern struct Slot104EC0 *D_002EB898[];
extern int D_002EB8A8[];
extern int D_002EB8B0[];
extern int D_002EB8B8[];

extern int func_0A0A10(int a, int b, int c, int d, int e, int f, unsigned int g);

static __inline__ int Weighted(int amount, int key)
{
    return amount * D_0025A5F8[(key >> 2) & 15];
}

void func_115B48(int count, int size, int key)
{
    int amount = count * size;
    int total = amount * 6;
    int kind = 6;
    unsigned int i;
    int bit;
    int w;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if (D_0023F334 & bit) {
            if (key == D_002EB8A8[i] && D_002EB8B0[i] == 0 && kind == D_002EB8B8[i]) {
                D_002EB898[i]->h_0A += total;
            } else if (func_0A0A10(D_002EB888[i], total, key, 6, 0, 0, i) == 0) {
                return;
            }
            w = Weighted(amount * 6, key);
            D_002EB8A8[i] = key;
            D_002EB8B0[i] = 0;
            D_002EB8B8[i] = kind;
            D_002EB888[i] += w;
            D_002EB890[i] -= w;
        }
    }
}
