/* RAC5 role
 * Symbol: func_0ADF20
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_0012DD00
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_0010D168 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_0019E578 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_087440 sets or clears an enable bit of a table entry by
 *   index, and func_0ADE10 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0ADF20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0ADF20 */
extern float D_0012DD00[];
extern float D_0019E5B8[];
extern float D_0019E578[];
extern int D_0019E5F8;
extern void *D_00114F44;
extern int D_00114F40;
extern int D_00114F3C;
extern int D_0010D168;
extern int D_00114EF8[3][5];
extern char D_00114F48;
extern int func_087440(unsigned int index, int enable);
extern void func_0ACDC8(void);
extern void func_0ADE10(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0ADF20(void)
{
    unsigned int i;
    unsigned int j;

    D_0019E5B8[5] = 1.0f;
    D_0019E5B8[14] = 0.0f;
    D_0019E5F8 = 0;
    D_00114F44 = 0;
    D_0019E5B8[8] = D_0012DD00[8];
    D_0019E5B8[9] = D_0012DD00[9];
    D_0019E5B8[11] = D_0012DD00[11];
    D_0019E5B8[1] = D_0012DD00[1];
    D_0019E5B8[2] = D_0012DD00[2];
    D_0019E5B8[3] = D_0012DD00[3];
    D_0019E5B8[4] = D_0012DD00[4];
    D_0019E5B8[6] = D_0012DD00[6];
    D_0019E5B8[7] = D_0012DD00[7];
    D_0019E5B8[13] = 0.0f;
    D_00114F3C = -1;
    D_0019E5B8[15] = D_0012DD00[15];
    D_0019E5B8[0] = 1.0f;
    D_0019E5B8[10] = 1.0f;
    D_00114F40 = -1;
    D_0019E5B8[12] = 0.115f;
    if (D_0010D168) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_0010D168 == D_00114EF8[i][j]) {
                    D_00114F3C = j;
                    D_00114F40 = i;
                }
                func_087440(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_0019E578, 0, 0x40);
    D_0019E578[0] = 1.0f;
    D_00114F48 = 0;
    D_0019E578[5] = 1.0f;
    D_0019E578[10] = 1.0f;
    func_087440(0x44A, 0);
    func_0ACDC8();
    func_0ADE10(0);
}
