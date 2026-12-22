/* RAC5 role
 * Symbol: func_0C5688
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_022448 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001D2318, read as three by six entries, and
 *   func_0A7ED0 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C5688; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C5688 */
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
extern int D_001D228C;
extern int D_001D2290;
extern int D_001D2294;
extern int D_001D2298[8];
extern Res *D_001D22B8;
extern Grp *D_001D22BC;
extern Ent *D_001D22C0[1];
extern char D_001D22C4;
extern char *D_001C4C2C;
extern int D_001CD688;
extern int D_001D2318[3][6];
extern Req *func_022448(unsigned int a, int b);
extern Res *func_07AC40(int id);
extern int func_0A7ED0(unsigned int id, int on);

void func_0C5688(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001C4C2C + 0x864);
    D_001D22B8 = 0;
    D_001D22BC = 0;
    D_001D22C0[0] = 0;
    D_001D22C4 = 0;
    for (u = 0; u < 8; u++)
        D_001D2298[u] = src[u];
    rq = func_022448(4, -1);
    if (rq != 0) {
        D_001D22B8 = func_07AC40(rq->id);
        if (D_001D22B8 != 0) {
            D_001D22BC = D_001D22B8->grp;
            if (D_001D22BC != 0) {
                for (k = 0; k < D_001D22BC->count; k++) {
                    if (D_001D22BC->items[k].key == rq->key)
                        D_001D22C0[0] = &D_001D22BC->items[k];
                }
            }
        }
    }
    D_001D228C = -1;
    D_001D2290 = -1;
    if (D_001CD688 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001CD688 == D_001D2318[i][j]) {
                    D_001D228C = j;
                    D_001D2290 = i;
                }
                func_0A7ED0(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0A7ED0(D_001D2294, 1);
    func_0A7ED0(0x44A, 0);
}
