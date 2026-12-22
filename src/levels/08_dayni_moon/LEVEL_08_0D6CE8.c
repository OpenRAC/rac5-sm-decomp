/* RAC5 role
 * Symbol: func_0D6CE8
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_024EF0 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_0024A558, read as three by six entries, and
 *   func_0B8F90 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D6CE8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D6CE8 */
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
extern int D_0024A4CC;
extern int D_0024A4D0;
extern int D_0024A4D4;
extern int D_0024A4D8[8];
extern Res *D_0024A4F8;
extern Grp *D_0024A4FC;
extern Ent *D_0024A500[1];
extern char D_0024A504;
extern char *D_0023CB2C;
extern int D_002458C8;
extern int D_0024A558[3][6];
extern Req *func_024EF0(unsigned int a, int b);
extern Res *func_0884D0(int id);
extern int func_0B8F90(unsigned int id, int on);

void func_0D6CE8(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_0023CB2C + 0x864);
    D_0024A4F8 = 0;
    D_0024A4FC = 0;
    D_0024A500[0] = 0;
    D_0024A504 = 0;
    for (u = 0; u < 8; u++)
        D_0024A4D8[u] = src[u];
    rq = func_024EF0(4, -1);
    if (rq != 0) {
        D_0024A4F8 = func_0884D0(rq->id);
        if (D_0024A4F8 != 0) {
            D_0024A4FC = D_0024A4F8->grp;
            if (D_0024A4FC != 0) {
                for (k = 0; k < D_0024A4FC->count; k++) {
                    if (D_0024A4FC->items[k].key == rq->key)
                        D_0024A500[0] = &D_0024A4FC->items[k];
                }
            }
        }
    }
    D_0024A4CC = -1;
    D_0024A4D0 = -1;
    if (D_002458C8 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_002458C8 == D_0024A558[i][j]) {
                    D_0024A4CC = j;
                    D_0024A4D0 = i;
                }
                func_0B8F90(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_0B8F90(D_0024A4D4, 1);
    func_0B8F90(0x44A, 0);
}
