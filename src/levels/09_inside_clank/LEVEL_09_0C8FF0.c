/* RAC5 role
 * Symbol: func_0C8FF0
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_023968 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001EB498, read as three by six entries, and
 *   func_0AB908 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C8FF0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C8FF0 */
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
extern int D_001EB40C;
extern int D_001EB410;
extern int D_001EB414;
extern int D_001EB418[8];
extern Res *D_001EB438;
extern Grp *D_001EB43C;
extern Ent *D_001EB440[1];
extern char D_001EB444;
extern char *D_001DDDAC;
extern int D_001E6808;
extern int D_001EB498[3][6];
extern Req *func_023968(unsigned int a, int b);
extern Res *func_07CFE0(int id);
extern int func_0AB908(unsigned int id, int on);

void func_0C8FF0(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001DDDAC + 0x864);
    D_001EB438 = 0;
    D_001EB43C = 0;
    D_001EB440[0] = 0;
    D_001EB444 = 0;
    for (u = 0; u < 8; u++)
        D_001EB418[u] = src[u];
    rq = func_023968(4, -1);
    if (rq != 0) {
        D_001EB438 = func_07CFE0(rq->id);
        if (D_001EB438 != 0) {
            D_001EB43C = D_001EB438->grp;
            if (D_001EB43C != 0) {
                for (k = 0; k < D_001EB43C->count; k++) {
                    if (D_001EB43C->items[k].key == rq->key)
                        D_001EB440[0] = &D_001EB43C->items[k];
                }
            }
        }
    }
    D_001EB40C = -1;
    D_001EB410 = -1;
    if (D_001E6808 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001E6808 == D_001EB498[i][j]) {
                    D_001EB40C = j;
                    D_001EB410 = i;
                }
                func_0AB908(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0AB908(D_001EB414, 1);
    func_0AB908(0x44A, 0);
}
