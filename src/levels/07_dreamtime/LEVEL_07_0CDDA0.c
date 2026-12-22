/* RAC5 role
 * Symbol: func_0CDDA0
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_024C38 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_00215998, read as three by six entries, and
 *   func_0B0658 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CDDA0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CDDA0 */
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
extern int D_0021590C;
extern int D_00215910;
extern int D_00215914;
extern int D_00215918[8];
extern Res *D_00215938;
extern Grp *D_0021593C;
extern Ent *D_00215940[1];
extern char D_00215944;
extern char *D_002082AC;
extern int D_00210D08;
extern int D_00215998[3][6];
extern Req *func_024C38(unsigned int a, int b);
extern Res *func_0826C8(int id);
extern int func_0B0658(unsigned int id, int on);

void func_0CDDA0(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_002082AC + 0x864);
    D_00215938 = 0;
    D_0021593C = 0;
    D_00215940[0] = 0;
    D_00215944 = 0;
    for (u = 0; u < 8; u++)
        D_00215918[u] = src[u];
    rq = func_024C38(4, -1);
    if (rq != 0) {
        D_00215938 = func_0826C8(rq->id);
        if (D_00215938 != 0) {
            D_0021593C = D_00215938->grp;
            if (D_0021593C != 0) {
                for (k = 0; k < D_0021593C->count; k++) {
                    if (D_0021593C->items[k].key == rq->key)
                        D_00215940[0] = &D_0021593C->items[k];
                }
            }
        }
    }
    D_0021590C = -1;
    D_00215910 = -1;
    if (D_00210D08 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_00210D08 == D_00215998[i][j]) {
                    D_0021590C = j;
                    D_00215910 = i;
                }
                func_0B0658(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0B0658(D_00215914, 1);
    func_0B0658(0x44A, 0);
}
