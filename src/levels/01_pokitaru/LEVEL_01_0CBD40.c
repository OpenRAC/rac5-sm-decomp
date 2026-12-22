/* RAC5 role
 * Symbol: func_0CBD40
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_024670 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_00201698, read as three by six entries, and
 *   func_0AE658 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0CBD40; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0CBD40 */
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
extern int D_0020160C;
extern int D_00201610;
extern int D_00201614;
extern int D_00201618[8];
extern Res *D_00201638;
extern Grp *D_0020163C;
extern Ent *D_00201640[1];
extern char D_00201644;
extern char *D_001F3FAC;
extern int D_001FCA08;
extern int D_00201698[3][6];
extern Req *func_024670(unsigned int a, int b);
extern Res *func_080560(int id);
extern int func_0AE658(unsigned int id, int on);

void func_0CBD40(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001F3FAC + 0x864);
    D_00201638 = 0;
    D_0020163C = 0;
    D_00201640[0] = 0;
    D_00201644 = 0;
    for (u = 0; u < 8; u++)
        D_00201618[u] = src[u];
    rq = func_024670(4, -1);
    if (rq != 0) {
        D_00201638 = func_080560(rq->id);
        if (D_00201638 != 0) {
            D_0020163C = D_00201638->grp;
            if (D_0020163C != 0) {
                for (k = 0; k < D_0020163C->count; k++) {
                    if (D_0020163C->items[k].key == rq->key)
                        D_00201640[0] = &D_0020163C->items[k];
                }
            }
        }
    }
    D_0020160C = -1;
    D_00201610 = -1;
    if (D_001FCA08 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001FCA08 == D_00201698[i][j]) {
                    D_0020160C = j;
                    D_00201610 = i;
                }
                func_0AE658(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0AE658(D_00201614, 1);
    func_0AE658(0x44A, 0);
}
