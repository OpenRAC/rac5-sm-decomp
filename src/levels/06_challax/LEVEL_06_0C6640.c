/* RAC5 role
 * Symbol: func_0C6640
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_022D78 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001F0598, read as three by six entries, and
 *   func_0A8E28 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C6640; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C6640 */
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
extern int D_001F050C;
extern int D_001F0510;
extern int D_001F0514;
extern int D_001F0518[8];
extern Res *D_001F0538;
extern Grp *D_001F053C;
extern Ent *D_001F0540[1];
extern char D_001F0544;
extern char *D_001E2EAC;
extern int D_001EB908;
extern int D_001F0598[3][6];
extern Req *func_022D78(unsigned int a, int b);
extern Res *func_07A140(int id);
extern int func_0A8E28(unsigned int id, int on);

void func_0C6640(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001E2EAC + 0x864);
    D_001F0538 = 0;
    D_001F053C = 0;
    D_001F0540[0] = 0;
    D_001F0544 = 0;
    for (u = 0; u < 8; u++)
        D_001F0518[u] = src[u];
    rq = func_022D78(4, -1);
    if (rq != 0) {
        D_001F0538 = func_07A140(rq->id);
        if (D_001F0538 != 0) {
            D_001F053C = D_001F0538->grp;
            if (D_001F053C != 0) {
                for (k = 0; k < D_001F053C->count; k++) {
                    if (D_001F053C->items[k].key == rq->key)
                        D_001F0540[0] = &D_001F053C->items[k];
                }
            }
        }
    }
    D_001F050C = -1;
    D_001F0510 = -1;
    if (D_001EB908 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001EB908 == D_001F0598[i][j]) {
                    D_001F050C = j;
                    D_001F0510 = i;
                }
                func_0A8E28(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0A8E28(D_001F0514, 1);
    func_0A8E28(0x44A, 0);
}
