/* RAC5 role
 * Symbol: func_0D15D8
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_0242F0 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_0021AB58, read as three by six entries, and
 *   func_0B38A8 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D15D8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D15D8 */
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
extern int D_0021AACC;
extern int D_0021AAD0;
extern int D_0021AAD4;
extern int D_0021AAD8[8];
extern Res *D_0021AAF8;
extern Grp *D_0021AAFC;
extern Ent *D_0021AB00[1];
extern char D_0021AB04;
extern char *D_0020D12C;
extern int D_00215EC8;
extern int D_0021AB58[3][6];
extern Req *func_0242F0(unsigned int a, int b);
extern Res *func_0839C0(int id);
extern int func_0B38A8(unsigned int id, int on);

void func_0D15D8(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_0020D12C + 0x864);
    D_0021AAF8 = 0;
    D_0021AAFC = 0;
    D_0021AB00[0] = 0;
    D_0021AB04 = 0;
    for (u = 0; u < 8; u++)
        D_0021AAD8[u] = src[u];
    rq = func_0242F0(4, -1);
    if (rq != 0) {
        D_0021AAF8 = func_0839C0(rq->id);
        if (D_0021AAF8 != 0) {
            D_0021AAFC = D_0021AAF8->grp;
            if (D_0021AAFC != 0) {
                for (k = 0; k < D_0021AAFC->count; k++) {
                    if (D_0021AAFC->items[k].key == rq->key)
                        D_0021AB00[0] = &D_0021AAFC->items[k];
                }
            }
        }
    }
    D_0021AACC = -1;
    D_0021AAD0 = -1;
    if (D_00215EC8 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_00215EC8 == D_0021AB58[i][j]) {
                    D_0021AACC = j;
                    D_0021AAD0 = i;
                }
                func_0B38A8(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0B38A8(D_0021AAD4, 1);
    func_0B38A8(0x44A, 0);
}
