/* RAC5 role
 * Symbol: func_0D5738
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_00220D40
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_00205A08 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_003360B8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0AF770 sets or clears an enable bit of a table entry by
 *   index, and func_0D5628 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D5738; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D5738 */
extern float D_00220D40[];
extern float D_003360F8[];
extern float D_003360B8[];
extern int D_00336138;
extern void *D_0020D9B4;
extern int D_0020D9B0;
extern int D_0020D9AC;
extern int D_00205A08;
extern int D_0020D968[3][5];
extern char D_0020D9B8;
extern int func_0AF770(unsigned int index, int enable);
extern void func_0D45E0(void);
extern void func_0D5628(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0D5738(void)
{
    unsigned int i;
    unsigned int j;

    D_003360F8[5] = 1.0f;
    D_003360F8[14] = 0.0f;
    D_00336138 = 0;
    D_0020D9B4 = 0;
    D_003360F8[8] = D_00220D40[8];
    D_003360F8[9] = D_00220D40[9];
    D_003360F8[11] = D_00220D40[11];
    D_003360F8[1] = D_00220D40[1];
    D_003360F8[2] = D_00220D40[2];
    D_003360F8[3] = D_00220D40[3];
    D_003360F8[4] = D_00220D40[4];
    D_003360F8[6] = D_00220D40[6];
    D_003360F8[7] = D_00220D40[7];
    D_003360F8[13] = 0.0f;
    D_0020D9AC = -1;
    D_003360F8[15] = D_00220D40[15];
    D_003360F8[0] = 1.0f;
    D_003360F8[10] = 1.0f;
    D_0020D9B0 = -1;
    D_003360F8[12] = 0.115f;
    if (D_00205A08) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_00205A08 == D_0020D968[i][j]) {
                    D_0020D9AC = j;
                    D_0020D9B0 = i;
                }
                func_0AF770(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_003360B8, 0, 0x40);
    D_003360B8[0] = 1.0f;
    D_0020D9B8 = 0;
    D_003360B8[5] = 1.0f;
    D_003360B8[10] = 1.0f;
    func_0AF770(0x44A, 0);
    func_0D45E0();
    func_0D5628(0);
}
