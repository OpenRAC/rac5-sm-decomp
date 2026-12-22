/* RAC5 role
 * Symbol: func_0B4938
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_0016C540
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_00151688 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_002444F8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_08EF20 sets or clears an enable bit of a table entry by
 *   index, and func_0B4828 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B4938; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0B4938 */
extern float D_0016C540[];
extern float D_00244538[];
extern float D_002444F8[];
extern int D_00244578;
extern void *D_00159634;
extern int D_00159630;
extern int D_0015962C;
extern int D_00151688;
extern int D_001595E8[3][5];
extern char D_00159638;
extern int func_08EF20(unsigned int index, int enable);
extern void func_0B37E0(void);
extern void func_0B4828(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0B4938(void)
{
    unsigned int i;
    unsigned int j;

    D_00244538[5] = 1.0f;
    D_00244538[14] = 0.0f;
    D_00244578 = 0;
    D_00159634 = 0;
    D_00244538[8] = D_0016C540[8];
    D_00244538[9] = D_0016C540[9];
    D_00244538[11] = D_0016C540[11];
    D_00244538[1] = D_0016C540[1];
    D_00244538[2] = D_0016C540[2];
    D_00244538[3] = D_0016C540[3];
    D_00244538[4] = D_0016C540[4];
    D_00244538[6] = D_0016C540[6];
    D_00244538[7] = D_0016C540[7];
    D_00244538[13] = 0.0f;
    D_0015962C = -1;
    D_00244538[15] = D_0016C540[15];
    D_00244538[0] = 1.0f;
    D_00244538[10] = 1.0f;
    D_00159630 = -1;
    D_00244538[12] = 0.115f;
    if (D_00151688) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_00151688 == D_001595E8[i][j]) {
                    D_0015962C = j;
                    D_00159630 = i;
                }
                func_08EF20(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_002444F8, 0, 0x40);
    D_002444F8[0] = 1.0f;
    D_00159638 = 0;
    D_002444F8[5] = 1.0f;
    D_002444F8[10] = 1.0f;
    func_08EF20(0x44A, 0);
    func_0B37E0();
    func_0B4828(0);
}
