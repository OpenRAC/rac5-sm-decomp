/* RAC5 role
 * Symbol: func_0DF2A0
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_00261A40
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_002458C8 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_0037BF38 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0B8F90 sets or clears an enable bit of a table entry by
 *   index, and func_0DF190 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DF2A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DF2A0 */
extern float D_00261A40[];
extern float D_0037BF78[];
extern float D_0037BF38[];
extern int D_0037BFB8;
extern void *D_0024D874;
extern int D_0024D870;
extern int D_0024D86C;
extern int D_002458C8;
extern int D_0024D828[3][5];
extern char D_0024D878;
extern int func_0B8F90(unsigned int index, int enable);
extern void func_0DE148(void);
extern void func_0DF190(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0DF2A0(void)
{
    unsigned int i;
    unsigned int j;

    D_0037BF78[5] = 1.0f;
    D_0037BF78[14] = 0.0f;
    D_0037BFB8 = 0;
    D_0024D874 = 0;
    D_0037BF78[8] = D_00261A40[8];
    D_0037BF78[9] = D_00261A40[9];
    D_0037BF78[11] = D_00261A40[11];
    D_0037BF78[1] = D_00261A40[1];
    D_0037BF78[2] = D_00261A40[2];
    D_0037BF78[3] = D_00261A40[3];
    D_0037BF78[4] = D_00261A40[4];
    D_0037BF78[6] = D_00261A40[6];
    D_0037BF78[7] = D_00261A40[7];
    D_0037BF78[13] = 0.0f;
    D_0024D86C = -1;
    D_0037BF78[15] = D_00261A40[15];
    D_0037BF78[0] = 1.0f;
    D_0037BF78[10] = 1.0f;
    D_0024D870 = -1;
    D_0037BF78[12] = 0.115f;
    if (D_002458C8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_002458C8 == D_0024D828[i][j]) {
                    D_0024D86C = j;
                    D_0024D870 = i;
                }
                func_0B8F90(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_0037BF38, 0, 0x40);
    D_0037BF38[0] = 1.0f;
    D_0024D878 = 0;
    D_0037BF38[5] = 1.0f;
    D_0037BF38[10] = 1.0f;
    func_0B8F90(0x44A, 0);
    func_0DE148();
    func_0DF190(0);
}
