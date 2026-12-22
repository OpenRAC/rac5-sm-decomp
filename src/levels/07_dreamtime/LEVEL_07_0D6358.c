/* RAC5 role
 * Symbol: func_0D6358
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_0022CAC0
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_00210D08 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_003425B8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0B0658 sets or clears an enable bit of a table entry by
 *   index, and func_0D6248 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D6358; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D6358 */
extern float D_0022CAC0[];
extern float D_003425F8[];
extern float D_003425B8[];
extern int D_00342638;
extern void *D_00218CB4;
extern int D_00218CB0;
extern int D_00218CAC;
extern int D_00210D08;
extern int D_00218C68[3][5];
extern char D_00218CB8;
extern int func_0B0658(unsigned int index, int enable);
extern void func_0D5200(void);
extern void func_0D6248(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0D6358(void)
{
    unsigned int i;
    unsigned int j;

    D_003425F8[5] = 1.0f;
    D_003425F8[14] = 0.0f;
    D_00342638 = 0;
    D_00218CB4 = 0;
    D_003425F8[8] = D_0022CAC0[8];
    D_003425F8[9] = D_0022CAC0[9];
    D_003425F8[11] = D_0022CAC0[11];
    D_003425F8[1] = D_0022CAC0[1];
    D_003425F8[2] = D_0022CAC0[2];
    D_003425F8[3] = D_0022CAC0[3];
    D_003425F8[4] = D_0022CAC0[4];
    D_003425F8[6] = D_0022CAC0[6];
    D_003425F8[7] = D_0022CAC0[7];
    D_003425F8[13] = 0.0f;
    D_00218CAC = -1;
    D_003425F8[15] = D_0022CAC0[15];
    D_003425F8[0] = 1.0f;
    D_003425F8[10] = 1.0f;
    D_00218CB0 = -1;
    D_003425F8[12] = 0.115f;
    if (D_00210D08) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_00210D08 == D_00218C68[i][j]) {
                    D_00218CAC = j;
                    D_00218CB0 = i;
                }
                func_0B0658(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_003425B8, 0, 0x40);
    D_003425B8[0] = 1.0f;
    D_00218CB8 = 0;
    D_003425B8[5] = 1.0f;
    D_003425B8[10] = 1.0f;
    func_0B0658(0x44A, 0);
    func_0D5200();
    func_0D6248(0);
}
