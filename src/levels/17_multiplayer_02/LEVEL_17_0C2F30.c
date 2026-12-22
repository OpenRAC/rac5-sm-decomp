/* RAC5 role
 * Symbol: func_0C2F30
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_001C0100
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_0019E088 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_0026C038 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_09C240 sets or clears an enable bit of a table entry by
 *   index, and func_0C2E20 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C2F30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C2F30 */
extern float D_001C0100[];
extern float D_0026C078[];
extern float D_0026C038[];
extern int D_0026C0B8;
extern void *D_001A5E64;
extern int D_001A5E60;
extern int D_001A5E5C;
extern int D_0019E088;
extern int D_001A5E18[3][5];
extern char D_001A5E68;
extern int func_09C240(unsigned int index, int enable);
extern void func_0C1DD8(void);
extern void func_0C2E20(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0C2F30(void)
{
    unsigned int i;
    unsigned int j;

    D_0026C078[5] = 1.0f;
    D_0026C078[14] = 0.0f;
    D_0026C0B8 = 0;
    D_001A5E64 = 0;
    D_0026C078[8] = D_001C0100[8];
    D_0026C078[9] = D_001C0100[9];
    D_0026C078[11] = D_001C0100[11];
    D_0026C078[1] = D_001C0100[1];
    D_0026C078[2] = D_001C0100[2];
    D_0026C078[3] = D_001C0100[3];
    D_0026C078[4] = D_001C0100[4];
    D_0026C078[6] = D_001C0100[6];
    D_0026C078[7] = D_001C0100[7];
    D_0026C078[13] = 0.0f;
    D_001A5E5C = -1;
    D_0026C078[15] = D_001C0100[15];
    D_0026C078[0] = 1.0f;
    D_0026C078[10] = 1.0f;
    D_001A5E60 = -1;
    D_0026C078[12] = 0.115f;
    if (D_0019E088) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_0019E088 == D_001A5E18[i][j]) {
                    D_001A5E5C = j;
                    D_001A5E60 = i;
                }
                func_09C240(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_0026C038, 0, 0x40);
    D_0026C038[0] = 1.0f;
    D_001A5E68 = 0;
    D_0026C038[5] = 1.0f;
    D_0026C038[10] = 1.0f;
    func_09C240(0x44A, 0);
    func_0C1DD8();
    func_0C2E20(0);
}
