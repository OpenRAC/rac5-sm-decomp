/* RAC5 role
 * Symbol: func_0D40E0
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_00230CC0
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_00215088 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_00347B38 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0AE3D8 sets or clears an enable bit of a table entry by
 *   index, and func_0D3FD0 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D40E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D40E0 */
extern float D_00230CC0[];
extern float D_00347B78[];
extern float D_00347B38[];
extern int D_00347BB8;
extern void *D_0021D034;
extern int D_0021D030;
extern int D_0021D02C;
extern int D_00215088;
extern int D_0021CFE8[3][5];
extern char D_0021D038;
extern int func_0AE3D8(unsigned int index, int enable);
extern void func_0D2F88(void);
extern void func_0D3FD0(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0D40E0(void)
{
    unsigned int i;
    unsigned int j;

    D_00347B78[5] = 1.0f;
    D_00347B78[14] = 0.0f;
    D_00347BB8 = 0;
    D_0021D034 = 0;
    D_00347B78[8] = D_00230CC0[8];
    D_00347B78[9] = D_00230CC0[9];
    D_00347B78[11] = D_00230CC0[11];
    D_00347B78[1] = D_00230CC0[1];
    D_00347B78[2] = D_00230CC0[2];
    D_00347B78[3] = D_00230CC0[3];
    D_00347B78[4] = D_00230CC0[4];
    D_00347B78[6] = D_00230CC0[6];
    D_00347B78[7] = D_00230CC0[7];
    D_00347B78[13] = 0.0f;
    D_0021D02C = -1;
    D_00347B78[15] = D_00230CC0[15];
    D_00347B78[0] = 1.0f;
    D_00347B78[10] = 1.0f;
    D_0021D030 = -1;
    D_00347B78[12] = 0.115f;
    if (D_00215088) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_00215088 == D_0021CFE8[i][j]) {
                    D_0021D02C = j;
                    D_0021D030 = i;
                }
                func_0AE3D8(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_00347B38, 0, 0x40);
    D_00347B38[0] = 1.0f;
    D_0021D038 = 0;
    D_00347B38[5] = 1.0f;
    D_00347B38[10] = 1.0f;
    func_0AE3D8(0x44A, 0);
    func_0D2F88();
    func_0D3FD0(0);
}
