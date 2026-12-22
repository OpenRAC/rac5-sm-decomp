/* RAC5 role
 * Symbol: func_0AC388
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_01E9D8 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_00156318, read as three by six entries, and
 *   func_08EF20 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0AC388; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0AC388 */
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
extern int D_0015628C;
extern int D_00156290;
extern int D_00156294;
extern int D_00156298[8];
extern Res *D_001562B8;
extern Grp *D_001562BC;
extern Ent *D_001562C0[1];
extern char D_001562C4;
extern char *D_00148C2C;
extern int D_00151688;
extern int D_00156318[3][6];
extern Req *func_01E9D8(unsigned int a, int b);
extern Res *func_065040(int id);
extern int func_08EF20(unsigned int id, int on);

void func_0AC388(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_00148C2C + 0x864);
    D_001562B8 = 0;
    D_001562BC = 0;
    D_001562C0[0] = 0;
    D_001562C4 = 0;
    for (u = 0; u < 8; u++)
        D_00156298[u] = src[u];
    rq = func_01E9D8(4, -1);
    if (rq != 0) {
        D_001562B8 = func_065040(rq->id);
        if (D_001562B8 != 0) {
            D_001562BC = D_001562B8->grp;
            if (D_001562BC != 0) {
                for (k = 0; k < D_001562BC->count; k++) {
                    if (D_001562BC->items[k].key == rq->key)
                        D_001562C0[0] = &D_001562BC->items[k];
                }
            }
        }
    }
    D_0015628C = -1;
    D_00156290 = -1;
    if (D_00151688 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_00151688 == D_00156318[i][j]) {
                    D_0015628C = j;
                    D_00156290 = i;
                }
                func_08EF20(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_08EF20(D_00156294, 1);
    func_08EF20(0x44A, 0);
}
