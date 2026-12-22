/* RAC5 role
 * Symbol: func_0DAC88
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_0022CD40
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_002119C8 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_003441B8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0B4F68 sets or clears an enable bit of a table entry by
 *   index, and func_0DAB78 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DAC88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DAC88 */
extern float D_0022CD40[];
extern float D_003441F8[];
extern float D_003441B8[];
extern int D_00344238;
extern void *D_00219974;
extern int D_00219970;
extern int D_0021996C;
extern int D_002119C8;
extern int D_00219928[3][5];
extern char D_00219978;
extern int func_0B4F68(unsigned int index, int enable);
extern void func_0D9B30(void);
extern void func_0DAB78(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0DAC88(void)
{
    unsigned int i;
    unsigned int j;

    D_003441F8[5] = 1.0f;
    D_003441F8[14] = 0.0f;
    D_00344238 = 0;
    D_00219974 = 0;
    D_003441F8[8] = D_0022CD40[8];
    D_003441F8[9] = D_0022CD40[9];
    D_003441F8[11] = D_0022CD40[11];
    D_003441F8[1] = D_0022CD40[1];
    D_003441F8[2] = D_0022CD40[2];
    D_003441F8[3] = D_0022CD40[3];
    D_003441F8[4] = D_0022CD40[4];
    D_003441F8[6] = D_0022CD40[6];
    D_003441F8[7] = D_0022CD40[7];
    D_003441F8[13] = 0.0f;
    D_0021996C = -1;
    D_003441F8[15] = D_0022CD40[15];
    D_003441F8[0] = 1.0f;
    D_003441F8[10] = 1.0f;
    D_00219970 = -1;
    D_003441F8[12] = 0.115f;
    if (D_002119C8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_002119C8 == D_00219928[i][j]) {
                    D_0021996C = j;
                    D_00219970 = i;
                }
                func_0B4F68(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_003441B8, 0, 0x40);
    D_003441B8[0] = 1.0f;
    D_00219978 = 0;
    D_003441B8[5] = 1.0f;
    D_003441B8[10] = 1.0f;
    func_0B4F68(0x44A, 0);
    func_0D9B30();
    func_0DAB78(0);
}
