/* RAC5 role
 * Symbol: func_0CA2E8
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_023608 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001F0A18, read as three by six entries, and
 *   func_0ACC18 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CA2E8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CA2E8 */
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
extern int D_001F098C;
extern int D_001F0990;
extern int D_001F0994;
extern int D_001F0998[8];
extern Res *D_001F09B8;
extern Grp *D_001F09BC;
extern Ent *D_001F09C0[1];
extern char D_001F09C4;
extern char *D_001E332C;
extern int D_001EBD88;
extern int D_001F0A18[3][6];
extern Req *func_023608(unsigned int a, int b);
extern Res *func_07DC00(int id);
extern int func_0ACC18(unsigned int id, int on);

void func_0CA2E8(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001E332C + 0x864);
    D_001F09B8 = 0;
    D_001F09BC = 0;
    D_001F09C0[0] = 0;
    D_001F09C4 = 0;
    for (u = 0; u < 8; u++)
        D_001F0998[u] = src[u];
    rq = func_023608(4, -1);
    if (rq != 0) {
        D_001F09B8 = func_07DC00(rq->id);
        if (D_001F09B8 != 0) {
            D_001F09BC = D_001F09B8->grp;
            if (D_001F09BC != 0) {
                for (k = 0; k < D_001F09BC->count; k++) {
                    if (D_001F09BC->items[k].key == rq->key)
                        D_001F09C0[0] = &D_001F09BC->items[k];
                }
            }
        }
    }
    D_001F098C = -1;
    D_001F0990 = -1;
    if (D_001EBD88 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_001EBD88 == D_001F0A18[i][j]) {
                    D_001F098C = j;
                    D_001F0990 = i;
                }
                func_0ACC18(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0ACC18(D_001F0994, 1);
    func_0ACC18(0x44A, 0);
}
