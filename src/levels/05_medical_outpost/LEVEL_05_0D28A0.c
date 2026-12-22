/* RAC5 role
 * Symbol: func_0D28A0
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_00206CC0
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001EBD88 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_00318B78 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0ACC18 sets or clears an enable bit of a table entry by
 *   index, and func_0D2790 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D28A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D28A0 */
extern float D_00206CC0[];
extern float D_00318BB8[];
extern float D_00318B78[];
extern int D_00318BF8;
extern void *D_001F3D34;
extern int D_001F3D30;
extern int D_001F3D2C;
extern int D_001EBD88;
extern int D_001F3CE8[3][5];
extern char D_001F3D38;
extern int func_0ACC18(unsigned int index, int enable);
extern void func_0D1748(void);
extern void func_0D2790(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0D28A0(void)
{
    unsigned int i;
    unsigned int j;

    D_00318BB8[5] = 1.0f;
    D_00318BB8[14] = 0.0f;
    D_00318BF8 = 0;
    D_001F3D34 = 0;
    D_00318BB8[8] = D_00206CC0[8];
    D_00318BB8[9] = D_00206CC0[9];
    D_00318BB8[11] = D_00206CC0[11];
    D_00318BB8[1] = D_00206CC0[1];
    D_00318BB8[2] = D_00206CC0[2];
    D_00318BB8[3] = D_00206CC0[3];
    D_00318BB8[4] = D_00206CC0[4];
    D_00318BB8[6] = D_00206CC0[6];
    D_00318BB8[7] = D_00206CC0[7];
    D_00318BB8[13] = 0.0f;
    D_001F3D2C = -1;
    D_00318BB8[15] = D_00206CC0[15];
    D_00318BB8[0] = 1.0f;
    D_00318BB8[10] = 1.0f;
    D_001F3D30 = -1;
    D_00318BB8[12] = 0.115f;
    if (D_001EBD88) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001EBD88 == D_001F3CE8[i][j]) {
                    D_001F3D2C = j;
                    D_001F3D30 = i;
                }
                func_0ACC18(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_00318B78, 0, 0x40);
    D_00318B78[0] = 1.0f;
    D_001F3D38 = 0;
    D_00318B78[5] = 1.0f;
    D_00318B78[10] = 1.0f;
    func_0ACC18(0x44A, 0);
    func_0D1748();
    func_0D2790(0);
}
