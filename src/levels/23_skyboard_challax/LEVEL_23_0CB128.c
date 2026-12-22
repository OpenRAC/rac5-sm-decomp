/* RAC5 role
 * Symbol: func_0CB128
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_001EAF40
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001CFE08 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_002FE0F8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0A53C8 sets or clears an enable bit of a table entry by
 *   index, and func_0CB018 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CB128; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CB128 */
extern float D_001EAF40[];
extern float D_002FE138[];
extern float D_002FE0F8[];
extern int D_002FE178;
extern void *D_001D7DB4;
extern int D_001D7DB0;
extern int D_001D7DAC;
extern int D_001CFE08;
extern int D_001D7D68[3][5];
extern char D_001D7DB8;
extern int func_0A53C8(unsigned int index, int enable);
extern void func_0C9FD0(void);
extern void func_0CB018(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0CB128(void)
{
    unsigned int i;
    unsigned int j;

    D_002FE138[5] = 1.0f;
    D_002FE138[14] = 0.0f;
    D_002FE178 = 0;
    D_001D7DB4 = 0;
    D_002FE138[8] = D_001EAF40[8];
    D_002FE138[9] = D_001EAF40[9];
    D_002FE138[11] = D_001EAF40[11];
    D_002FE138[1] = D_001EAF40[1];
    D_002FE138[2] = D_001EAF40[2];
    D_002FE138[3] = D_001EAF40[3];
    D_002FE138[4] = D_001EAF40[4];
    D_002FE138[6] = D_001EAF40[6];
    D_002FE138[7] = D_001EAF40[7];
    D_002FE138[13] = 0.0f;
    D_001D7DAC = -1;
    D_002FE138[15] = D_001EAF40[15];
    D_002FE138[0] = 1.0f;
    D_002FE138[10] = 1.0f;
    D_001D7DB0 = -1;
    D_002FE138[12] = 0.115f;
    if (D_001CFE08) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001CFE08 == D_001D7D68[i][j]) {
                    D_001D7DAC = j;
                    D_001D7DB0 = i;
                }
                func_0A53C8(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_002FE0F8, 0, 0x40);
    D_002FE0F8[0] = 1.0f;
    D_001D7DB8 = 0;
    D_002FE0F8[5] = 1.0f;
    D_002FE0F8[10] = 1.0f;
    func_0A53C8(0x44A, 0);
    func_0C9FD0();
    func_0CB018(0);
}
