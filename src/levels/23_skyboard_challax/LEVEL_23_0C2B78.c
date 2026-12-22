/* RAC5 role
 * Symbol: func_0C2B78
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_022710 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001D4A98, read as three by six entries, and
 *   func_0A53C8 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C2B78; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C2B78 */
typedef struct {
    char pad0[0x20];
    int key;
    char pad24[0x34 - 0x24];
} Ent;
typedef struct {
    char pad0[4];
    Ent *items;
    char pad8[0x3C - 8];
    unsigned char count;
} Grp;
typedef struct {
    char pad0[0x40];
    Grp *grp;
} Res;
typedef struct {
    int id;
    int key;
} Req;
extern int D_001D4A0C;
extern int D_001D4A10;
extern int D_001D4A14;
extern int D_001D4A18[8];
extern Res *D_001D4A38;
extern Grp *D_001D4A3C;
extern Ent *D_001D4A40[1];
extern char D_001D4A44;
extern char *D_001C73AC;
extern int D_001CFE08;
extern int D_001D4A98[3][6];
extern Req *func_022710(unsigned int a, int b);
extern Res *func_077960(int id);
extern int func_0A53C8(unsigned int id, int on);

void func_0C2B78(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001C73AC + 0x864);
    D_001D4A38 = 0;
    D_001D4A3C = 0;
    D_001D4A40[0] = 0;
    D_001D4A44 = 0;
    for (u = 0; u < 8; u++)
        D_001D4A18[u] = src[u];
    rq = func_022710(4, -1);
    if (rq != 0) {
        D_001D4A38 = func_077960(rq->id);
        if (D_001D4A38 != 0) {
            D_001D4A3C = D_001D4A38->grp;
            if (D_001D4A3C != 0) {
                for (k = 0; k < D_001D4A3C->count; k++) {
                    if (D_001D4A3C->items[k].key == rq->key)
                        D_001D4A40[0] = &D_001D4A3C->items[k];
                }
            }
        }
    }
    D_001D4A0C = -1;
    D_001D4A10 = -1;
    if (D_001CFE08 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001CFE08 == D_001D4A98[i][j]) {
                    D_001D4A0C = j;
                    D_001D4A10 = i;
                }
                func_0A53C8(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0A53C8(D_001D4A14, 1);
    func_0A53C8(0x44A, 0);
}
