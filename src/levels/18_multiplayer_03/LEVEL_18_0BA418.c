/* RAC5 role
 * Symbol: func_0BA418
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_021758 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001B09C8, read as three by six entries, and
 *   func_09BD58 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0BA418; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0BA418 */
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
extern int D_001B093C;
extern int D_001B0940;
extern int D_001B0944;
extern int D_001B0948[8];
extern Res *D_001B0968;
extern Grp *D_001B096C;
extern Ent *D_001B0970[1];
extern char D_001B0974;
extern char *D_001A2F34;
extern int D_001ABF08;
extern int D_001B09C8[3][6];
extern Req *func_021758(unsigned int a, int b);
extern Res *func_072850(int id);
extern int func_09BD58(unsigned int id, int on);

void func_0BA418(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001A2F34 + 0x864);
    D_001B0968 = 0;
    D_001B096C = 0;
    D_001B0970[0] = 0;
    D_001B0974 = 0;
    for (u = 0; u < 8; u++)
        D_001B0948[u] = src[u];
    rq = func_021758(4, -1);
    if (rq != 0) {
        D_001B0968 = func_072850(rq->id);
        if (D_001B0968 != 0) {
            D_001B096C = D_001B0968->grp;
            if (D_001B096C != 0) {
                for (k = 0; k < D_001B096C->count; k++) {
                    if (D_001B096C->items[k].key == rq->key)
                        D_001B0970[0] = &D_001B096C->items[k];
                }
            }
        }
    }
    D_001B093C = -1;
    D_001B0940 = -1;
    if (D_001ABF08 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001ABF08 == D_001B09C8[i][j]) {
                    D_001B093C = j;
                    D_001B0940 = i;
                }
                func_09BD58(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_09BD58(D_001B0944, 1);
    func_09BD58(0x44A, 0);
}
