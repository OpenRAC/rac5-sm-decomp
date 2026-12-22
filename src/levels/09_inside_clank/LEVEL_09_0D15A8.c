/* RAC5 role
 * Symbol: func_0D15A8
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_002019C0
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001E6808 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_00314438 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0AB908 sets or clears an enable bit of a table entry by
 *   index, and func_0D1498 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D15A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D15A8 */
extern float D_002019C0[];
extern float D_00314478[];
extern float D_00314438[];
extern int D_003144B8;
extern void *D_001EE7B4;
extern int D_001EE7B0;
extern int D_001EE7AC;
extern int D_001E6808;
extern int D_001EE768[3][5];
extern char D_001EE7B8;
extern int func_0AB908(unsigned int index, int enable);
extern void func_0D0450(void);
extern void func_0D1498(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0D15A8(void)
{
    unsigned int i;
    unsigned int j;

    D_00314478[5] = 1.0f;
    D_00314478[14] = 0.0f;
    D_003144B8 = 0;
    D_001EE7B4 = 0;
    D_00314478[8] = D_002019C0[8];
    D_00314478[9] = D_002019C0[9];
    D_00314478[11] = D_002019C0[11];
    D_00314478[1] = D_002019C0[1];
    D_00314478[2] = D_002019C0[2];
    D_00314478[3] = D_002019C0[3];
    D_00314478[4] = D_002019C0[4];
    D_00314478[6] = D_002019C0[6];
    D_00314478[7] = D_002019C0[7];
    D_00314478[13] = 0.0f;
    D_001EE7AC = -1;
    D_00314478[15] = D_002019C0[15];
    D_00314478[0] = 1.0f;
    D_00314478[10] = 1.0f;
    D_001EE7B0 = -1;
    D_00314478[12] = 0.115f;
    if (D_001E6808) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001E6808 == D_001EE768[i][j]) {
                    D_001EE7AC = j;
                    D_001EE7B0 = i;
                }
                func_0AB908(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_00314438, 0, 0x40);
    D_00314438[0] = 1.0f;
    D_001EE7B8 = 0;
    D_00314438[5] = 1.0f;
    D_00314438[10] = 1.0f;
    func_0AB908(0x44A, 0);
    func_0D0450();
    func_0D1498(0);
}
