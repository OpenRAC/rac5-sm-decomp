/* RAC5 role
 * Symbol: func_0C39F0
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_001CCC80
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001AAA88 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_0027AD38 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_09CD48 sets or clears an enable bit of a table entry by
 *   index, and func_0C38E0 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C39F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C39F0 */
extern float D_001CCC80[];
extern float D_0027AD78[];
extern float D_0027AD38[];
extern int D_0027ADB8;
extern void *D_001B2864;
extern int D_001B2860;
extern int D_001B285C;
extern int D_001AAA88;
extern int D_001B2818[3][5];
extern char D_001B2868;
extern int func_09CD48(unsigned int index, int enable);
extern void func_0C2898(void);
extern void func_0C38E0(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0C39F0(void)
{
    unsigned int i;
    unsigned int j;

    D_0027AD78[5] = 1.0f;
    D_0027AD78[14] = 0.0f;
    D_0027ADB8 = 0;
    D_001B2864 = 0;
    D_0027AD78[8] = D_001CCC80[8];
    D_0027AD78[9] = D_001CCC80[9];
    D_0027AD78[11] = D_001CCC80[11];
    D_0027AD78[1] = D_001CCC80[1];
    D_0027AD78[2] = D_001CCC80[2];
    D_0027AD78[3] = D_001CCC80[3];
    D_0027AD78[4] = D_001CCC80[4];
    D_0027AD78[6] = D_001CCC80[6];
    D_0027AD78[7] = D_001CCC80[7];
    D_0027AD78[13] = 0.0f;
    D_001B285C = -1;
    D_0027AD78[15] = D_001CCC80[15];
    D_0027AD78[0] = 1.0f;
    D_0027AD78[10] = 1.0f;
    D_001B2860 = -1;
    D_0027AD78[12] = 0.115f;
    if (D_001AAA88) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001AAA88 == D_001B2818[i][j]) {
                    D_001B285C = j;
                    D_001B2860 = i;
                }
                func_09CD48(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_0027AD38, 0, 0x40);
    D_0027AD38[0] = 1.0f;
    D_001B2868 = 0;
    D_0027AD38[5] = 1.0f;
    D_0027AD38[10] = 1.0f;
    func_09CD48(0x44A, 0);
    func_0C2898();
    func_0C38E0(0);
}
