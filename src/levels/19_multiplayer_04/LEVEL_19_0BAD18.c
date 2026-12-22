/* RAC5 role
 * Symbol: func_0BAD18
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_021D50 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001B06C8, read as three by six entries, and
 *   func_09C5D8 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0BAD18; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0BAD18 */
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
extern int D_001B063C;
extern int D_001B0640;
extern int D_001B0644;
extern int D_001B0648[8];
extern Res *D_001B0668;
extern Grp *D_001B066C;
extern Ent *D_001B0670[1];
extern char D_001B0674;
extern char *D_001A2C34;
extern int D_001ABC08;
extern int D_001B06C8[3][6];
extern Req *func_021D50(unsigned int a, int b);
extern Res *func_0732E8(int id);
extern int func_09C5D8(unsigned int id, int on);

void func_0BAD18(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001A2C34 + 0x864);
    D_001B0668 = 0;
    D_001B066C = 0;
    D_001B0670[0] = 0;
    D_001B0674 = 0;
    for (u = 0; u < 8; u++)
        D_001B0648[u] = src[u];
    rq = func_021D50(4, -1);
    if (rq != 0) {
        D_001B0668 = func_0732E8(rq->id);
        if (D_001B0668 != 0) {
            D_001B066C = D_001B0668->grp;
            if (D_001B066C != 0) {
                for (k = 0; k < D_001B066C->count; k++) {
                    if (D_001B066C->items[k].key == rq->key)
                        D_001B0670[0] = &D_001B066C->items[k];
                }
            }
        }
    }
    D_001B063C = -1;
    D_001B0640 = -1;
    if (D_001ABC08 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001ABC08 == D_001B06C8[i][j]) {
                    D_001B063C = j;
                    D_001B0640 = i;
                }
                func_09C5D8(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_09C5D8(D_001B0644, 1);
    func_09C5D8(0x44A, 0);
}
