/* RAC5 role
 * Symbol: func_0D9B90
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_00231740
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_00215EC8 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_003474B8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0B38A8 sets or clears an enable bit of a table entry by
 *   index, and func_0D9A80 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D9B90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D9B90 */
extern float D_00231740[];
extern float D_003474F8[];
extern float D_003474B8[];
extern int D_00347538;
extern void *D_0021DE74;
extern int D_0021DE70;
extern int D_0021DE6C;
extern int D_00215EC8;
extern int D_0021DE28[3][5];
extern char D_0021DE78;
extern int func_0B38A8(unsigned int index, int enable);
extern void func_0D8A38(void);
extern void func_0D9A80(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0D9B90(void)
{
    unsigned int i;
    unsigned int j;

    D_003474F8[5] = 1.0f;
    D_003474F8[14] = 0.0f;
    D_00347538 = 0;
    D_0021DE74 = 0;
    D_003474F8[8] = D_00231740[8];
    D_003474F8[9] = D_00231740[9];
    D_003474F8[11] = D_00231740[11];
    D_003474F8[1] = D_00231740[1];
    D_003474F8[2] = D_00231740[2];
    D_003474F8[3] = D_00231740[3];
    D_003474F8[4] = D_00231740[4];
    D_003474F8[6] = D_00231740[6];
    D_003474F8[7] = D_00231740[7];
    D_003474F8[13] = 0.0f;
    D_0021DE6C = -1;
    D_003474F8[15] = D_00231740[15];
    D_003474F8[0] = 1.0f;
    D_003474F8[10] = 1.0f;
    D_0021DE70 = -1;
    D_003474F8[12] = 0.115f;
    if (D_00215EC8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_00215EC8 == D_0021DE28[i][j]) {
                    D_0021DE6C = j;
                    D_0021DE70 = i;
                }
                func_0B38A8(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_003474B8, 0, 0x40);
    D_003474B8[0] = 1.0f;
    D_0021DE78 = 0;
    D_003474B8[5] = 1.0f;
    D_003474B8[10] = 1.0f;
    func_0B38A8(0x44A, 0);
    func_0D8A38();
    func_0D9A80(0);
}
