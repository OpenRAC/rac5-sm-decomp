/* RAC5 role
 * Symbol: func_0BA980
 * Name: OpenSelectionGrid
 * Kind: inferred
 * Subsystem: Menu / Selection
 * Confidence: medium
 * Behavior: Clears the menu's current record, group and item, copies eight
 *   saved words into the slot list, and asks func_021A90 for the current item
 *   in category 4. If it exists, the matching record, its group and the item
 *   with the same key are stored. It then searches the three-by-six grid for
 *   the current id, stores its column and row, clears the highlight of all
 *   eighteen grid icons, and sets the highlight of the selected icon.
 * Evidence: The grid of ids is D_001A2B48, read as three by six entries, and
 *   func_09C240 sets or clears a flag bit of a screen element by index. Which
 *   menu screen this is and what category 4 holds are still unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0BA980; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0BA980 */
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
extern int D_001A2ABC;
extern int D_001A2AC0;
extern int D_001A2AC4;
extern int D_001A2AC8[8];
extern Res *D_001A2AE8;
extern Grp *D_001A2AEC;
extern Ent *D_001A2AF0[1];
extern char D_001A2AF4;
extern char *D_001950B4;
extern int D_0019E088;
extern int D_001A2B48[3][6];
extern Req *func_021A90(unsigned int a, int b);
extern Res *func_0738D0(int id);
extern int func_09C240(unsigned int id, int on);

void func_0BA980(void)
{
    int *src;
    unsigned int i;
    unsigned int j;
    unsigned int u;
    int k;
    Req *rq;

    src = (int *)(D_001950B4 + 0x864);
    D_001A2AE8 = 0;
    D_001A2AEC = 0;
    D_001A2AF0[0] = 0;
    D_001A2AF4 = 0;
    for (u = 0; u < 8; u++)
        D_001A2AC8[u] = src[u];
    rq = func_021A90(4, -1);
    if (rq != 0) {
        D_001A2AE8 = func_0738D0(rq->id);
        if (D_001A2AE8 != 0) {
            D_001A2AEC = D_001A2AE8->grp;
            if (D_001A2AEC != 0) {
                for (k = 0; k < D_001A2AEC->count; k++) {
                    if (D_001A2AEC->items[k].key == rq->key)
                        D_001A2AF0[0] = &D_001A2AEC->items[k];
                }
            }
        }
    }
    D_001A2ABC = -1;
    D_001A2AC0 = -1;
    if (D_0019E088 != 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 6; j++) {
                if (D_0019E088 == D_001A2B48[i][j]) {
                    D_001A2ABC = j;
                    D_001A2AC0 = i;
                }
                func_09C240(0x425 + i * 6 + j, 0);
            }
        }
    }
    func_09C240(D_001A2AC4, 1);
    func_09C240(0x44A, 0);
}
