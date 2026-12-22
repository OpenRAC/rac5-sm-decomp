/* RAC5 role
 * Symbol: func_0CD180
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_023FD8 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_0020A698, read as three by six entries, and
 *   func_0AF770 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CD180; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CD180 */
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
extern int D_0020A60C;
extern int D_0020A610;
extern int D_0020A614;
extern int D_0020A618[8];
extern Res *D_0020A638;
extern Grp *D_0020A63C;
extern Ent *D_0020A640[1];
extern char D_0020A644;
extern char *D_001FCFAC;
extern int D_00205A08;
extern int D_0020A698[3][6];
extern Req *func_023FD8(unsigned int a, int b);
extern Res *func_080B90(int id);
extern int func_0AF770(unsigned int id, int on);

void func_0CD180(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001FCFAC + 0x864);
    D_0020A638 = 0;
    D_0020A63C = 0;
    D_0020A640[0] = 0;
    D_0020A644 = 0;
    for (u = 0; u < 8; u++)
        D_0020A618[u] = src[u];
    rq = func_023FD8(4, -1);
    if (rq != 0) {
        D_0020A638 = func_080B90(rq->id);
        if (D_0020A638 != 0) {
            D_0020A63C = D_0020A638->grp;
            if (D_0020A63C != 0) {
                for (k = 0; k < D_0020A63C->count; k++) {
                    if (D_0020A63C->items[k].key == rq->key)
                        D_0020A640[0] = &D_0020A63C->items[k];
                }
            }
        }
    }
    D_0020A60C = -1;
    D_0020A610 = -1;
    if (D_00205A08 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_00205A08 == D_0020A698[i][j]) {
                    D_0020A60C = j;
                    D_0020A610 = i;
                }
                func_0AF770(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0AF770(D_0020A614, 1);
    func_0AF770(0x44A, 0);
}
