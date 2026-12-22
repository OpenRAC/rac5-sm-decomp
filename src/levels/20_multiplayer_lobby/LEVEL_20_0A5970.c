/* RAC5 role
 * Symbol: func_0A5970
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_01EE10 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_00111C28, read as three by six entries, and
 *   func_087440 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A5970; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A5970 */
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
extern int D_00111B9C;
extern int D_00111BA0;
extern int D_00111BA4;
extern int D_00111BA8[8];
extern Res *D_00111BC8;
extern Grp *D_00111BCC;
extern Ent *D_00111BD0[1];
extern char D_00111BD4;
extern char *D_00104194;
extern int D_0010D168;
extern int D_00111C28[3][6];
extern Req *func_01EE10(unsigned int a, int b);
extern Res *func_062190(int id);
extern int func_087440(unsigned int id, int on);

void func_0A5970(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_00104194 + 0x864);
    D_00111BC8 = 0;
    D_00111BCC = 0;
    D_00111BD0[0] = 0;
    D_00111BD4 = 0;
    for (u = 0; u < 8; u++)
        D_00111BA8[u] = src[u];
    rq = func_01EE10(4, -1);
    if (rq != 0) {
        D_00111BC8 = func_062190(rq->id);
        if (D_00111BC8 != 0) {
            D_00111BCC = D_00111BC8->grp;
            if (D_00111BCC != 0) {
                for (k = 0; k < D_00111BCC->count; k++) {
                    if (D_00111BCC->items[k].key == rq->key)
                        D_00111BD0[0] = &D_00111BCC->items[k];
                }
            }
        }
    }
    D_00111B9C = -1;
    D_00111BA0 = -1;
    if (D_0010D168 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_0010D168 == D_00111C28[i][j]) {
                    D_00111B9C = j;
                    D_00111BA0 = i;
                }
                func_087440(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_087440(D_00111BA4, 1);
    func_087440(0x44A, 0);
}
