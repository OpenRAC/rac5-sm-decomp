/* RAC5 role
 * Symbol: func_0D42F8
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_00217DC0
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001FCA08 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_0032CCB8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0AE658 sets or clears an enable bit of a table entry by
 *   index, and func_0D41E8 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D42F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D42F8 */
extern float D_00217DC0[];
extern float D_0032CCF8[];
extern float D_0032CCB8[];
extern int D_0032CD38;
extern void *D_002049B4;
extern int D_002049B0;
extern int D_002049AC;
extern int D_001FCA08;
extern int D_00204968[3][5];
extern char D_002049B8;
extern int func_0AE658(unsigned int index, int enable);
extern void func_0D31A0(void);
extern void func_0D41E8(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0D42F8(void)
{
    unsigned int i;
    unsigned int j;

    D_0032CCF8[5] = 1.0f;
    D_0032CCF8[14] = 0.0f;
    D_0032CD38 = 0;
    D_002049B4 = 0;
    D_0032CCF8[8] = D_00217DC0[8];
    D_0032CCF8[9] = D_00217DC0[9];
    D_0032CCF8[11] = D_00217DC0[11];
    D_0032CCF8[1] = D_00217DC0[1];
    D_0032CCF8[2] = D_00217DC0[2];
    D_0032CCF8[3] = D_00217DC0[3];
    D_0032CCF8[4] = D_00217DC0[4];
    D_0032CCF8[6] = D_00217DC0[6];
    D_0032CCF8[7] = D_00217DC0[7];
    D_0032CCF8[13] = 0.0f;
    D_002049AC = -1;
    D_0032CCF8[15] = D_00217DC0[15];
    D_0032CCF8[0] = 1.0f;
    D_0032CCF8[10] = 1.0f;
    D_002049B0 = -1;
    D_0032CCF8[12] = 0.115f;
    if (D_001FCA08) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001FCA08 == D_00204968[i][j]) {
                    D_002049AC = j;
                    D_002049B0 = i;
                }
                func_0AE658(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_0032CCB8, 0, 0x40);
    D_0032CCB8[0] = 1.0f;
    D_002049B8 = 0;
    D_0032CCB8[5] = 1.0f;
    D_0032CCB8[10] = 1.0f;
    func_0AE658(0x44A, 0);
    func_0D31A0();
    func_0D41E8(0);
}
