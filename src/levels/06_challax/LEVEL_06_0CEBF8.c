/* RAC5 role
 * Symbol: func_0CEBF8
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_00206C40
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001EB908 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_00319A38 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0A8E28 sets or clears an enable bit of a table entry by
 *   index, and func_0CEAE8 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CEBF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CEBF8 */
extern float D_00206C40[];
extern float D_00319A78[];
extern float D_00319A38[];
extern int D_00319AB8;
extern void *D_001F38B4;
extern int D_001F38B0;
extern int D_001F38AC;
extern int D_001EB908;
extern int D_001F3868[3][5];
extern char D_001F38B8;
extern int func_0A8E28(unsigned int index, int enable);
extern void func_0CDAA0(void);
extern void func_0CEAE8(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0CEBF8(void)
{
    unsigned int i;
    unsigned int j;

    D_00319A78[5] = 1.0f;
    D_00319A78[14] = 0.0f;
    D_00319AB8 = 0;
    D_001F38B4 = 0;
    D_00319A78[8] = D_00206C40[8];
    D_00319A78[9] = D_00206C40[9];
    D_00319A78[11] = D_00206C40[11];
    D_00319A78[1] = D_00206C40[1];
    D_00319A78[2] = D_00206C40[2];
    D_00319A78[3] = D_00206C40[3];
    D_00319A78[4] = D_00206C40[4];
    D_00319A78[6] = D_00206C40[6];
    D_00319A78[7] = D_00206C40[7];
    D_00319A78[13] = 0.0f;
    D_001F38AC = -1;
    D_00319A78[15] = D_00206C40[15];
    D_00319A78[0] = 1.0f;
    D_00319A78[10] = 1.0f;
    D_001F38B0 = -1;
    D_00319A78[12] = 0.115f;
    if (D_001EB908) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001EB908 == D_001F3868[i][j]) {
                    D_001F38AC = j;
                    D_001F38B0 = i;
                }
                func_0A8E28(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_00319A38, 0, 0x40);
    D_00319A38[0] = 1.0f;
    D_001F38B8 = 0;
    D_00319A38[5] = 1.0f;
    D_00319A38[10] = 1.0f;
    func_0A8E28(0x44A, 0);
    func_0CDAA0();
    func_0CEAE8(0);
}
