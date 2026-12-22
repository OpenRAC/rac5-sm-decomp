/* RAC5 role
 * Symbol: func_0D26D0
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_024FD0 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_00216658, read as three by six entries, and
 *   func_0B4F68 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D26D0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D26D0 */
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
extern int D_002165CC;
extern int D_002165D0;
extern int D_002165D4;
extern int D_002165D8[8];
extern Res *D_002165F8;
extern Grp *D_002165FC;
extern Ent *D_00216600[1];
extern char D_00216604;
extern char *D_00208C2C;
extern int D_002119C8;
extern int D_00216658[3][6];
extern Req *func_024FD0(unsigned int a, int b);
extern Res *func_086E30(int id);
extern int func_0B4F68(unsigned int id, int on);

void func_0D26D0(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_00208C2C + 0x864);
    D_002165F8 = 0;
    D_002165FC = 0;
    D_00216600[0] = 0;
    D_00216604 = 0;
    for (u = 0; u < 8; u++)
        D_002165D8[u] = src[u];
    rq = func_024FD0(4, -1);
    if (rq != 0) {
        D_002165F8 = func_086E30(rq->id);
        if (D_002165F8 != 0) {
            D_002165FC = D_002165F8->grp;
            if (D_002165FC != 0) {
                for (k = 0; k < D_002165FC->count; k++) {
                    if (D_002165FC->items[k].key == rq->key)
                        D_00216600[0] = &D_002165FC->items[k];
                }
            }
        }
    }
    D_002165CC = -1;
    D_002165D0 = -1;
    if (D_002119C8 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_002119C8 == D_00216658[i][j]) {
                    D_002165CC = j;
                    D_002165D0 = i;
                }
                func_0B4F68(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0B4F68(D_002165D4, 1);
    func_0B4F68(0x44A, 0);
}
