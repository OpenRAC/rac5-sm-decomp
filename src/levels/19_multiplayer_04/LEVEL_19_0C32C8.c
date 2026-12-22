/* RAC5 role
 * Symbol: func_0C32C8
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_001CDE80
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001ABC08 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_0027AEB8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_09C5D8 sets or clears an enable bit of a table entry by
 *   index, and func_0C31B8 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C32C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C32C8 */
extern float D_001CDE80[];
extern float D_0027AEF8[];
extern float D_0027AEB8[];
extern int D_0027AF38;
extern void *D_001B39E4;
extern int D_001B39E0;
extern int D_001B39DC;
extern int D_001ABC08;
extern int D_001B3998[3][5];
extern char D_001B39E8;
extern int func_09C5D8(unsigned int index, int enable);
extern void func_0C2170(void);
extern void func_0C31B8(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0C32C8(void)
{
    unsigned int i;
    unsigned int j;

    D_0027AEF8[5] = 1.0f;
    D_0027AEF8[14] = 0.0f;
    D_0027AF38 = 0;
    D_001B39E4 = 0;
    D_0027AEF8[8] = D_001CDE80[8];
    D_0027AEF8[9] = D_001CDE80[9];
    D_0027AEF8[11] = D_001CDE80[11];
    D_0027AEF8[1] = D_001CDE80[1];
    D_0027AEF8[2] = D_001CDE80[2];
    D_0027AEF8[3] = D_001CDE80[3];
    D_0027AEF8[4] = D_001CDE80[4];
    D_0027AEF8[6] = D_001CDE80[6];
    D_0027AEF8[7] = D_001CDE80[7];
    D_0027AEF8[13] = 0.0f;
    D_001B39DC = -1;
    D_0027AEF8[15] = D_001CDE80[15];
    D_0027AEF8[0] = 1.0f;
    D_0027AEF8[10] = 1.0f;
    D_001B39E0 = -1;
    D_0027AEF8[12] = 0.115f;
    if (D_001ABC08) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001ABC08 == D_001B3998[i][j]) {
                    D_001B39DC = j;
                    D_001B39E0 = i;
                }
                func_09C5D8(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_0027AEB8, 0, 0x40);
    D_0027AEB8[0] = 1.0f;
    D_001B39E8 = 0;
    D_0027AEB8[5] = 1.0f;
    D_0027AEB8[10] = 1.0f;
    func_09C5D8(0x44A, 0);
    func_0C2170();
    func_0C31B8(0);
}
