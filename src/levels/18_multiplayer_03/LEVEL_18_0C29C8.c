/* RAC5 role
 * Symbol: func_0C29C8
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_001CE200
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001ABF08 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_0027B0B8 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_09BD58 sets or clears an enable bit of a table entry by
 *   index, and func_0C28B8 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C29C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C29C8 */
extern float D_001CE200[];
extern float D_0027B0F8[];
extern float D_0027B0B8[];
extern int D_0027B138;
extern void *D_001B3CE4;
extern int D_001B3CE0;
extern int D_001B3CDC;
extern int D_001ABF08;
extern int D_001B3C98[3][5];
extern char D_001B3CE8;
extern int func_09BD58(unsigned int index, int enable);
extern void func_0C1870(void);
extern void func_0C28B8(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0C29C8(void)
{
    unsigned int i;
    unsigned int j;

    D_0027B0F8[5] = 1.0f;
    D_0027B0F8[14] = 0.0f;
    D_0027B138 = 0;
    D_001B3CE4 = 0;
    D_0027B0F8[8] = D_001CE200[8];
    D_0027B0F8[9] = D_001CE200[9];
    D_0027B0F8[11] = D_001CE200[11];
    D_0027B0F8[1] = D_001CE200[1];
    D_0027B0F8[2] = D_001CE200[2];
    D_0027B0F8[3] = D_001CE200[3];
    D_0027B0F8[4] = D_001CE200[4];
    D_0027B0F8[6] = D_001CE200[6];
    D_0027B0F8[7] = D_001CE200[7];
    D_0027B0F8[13] = 0.0f;
    D_001B3CDC = -1;
    D_0027B0F8[15] = D_001CE200[15];
    D_0027B0F8[0] = 1.0f;
    D_0027B0F8[10] = 1.0f;
    D_001B3CE0 = -1;
    D_0027B0F8[12] = 0.115f;
    if (D_001ABF08) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001ABF08 == D_001B3C98[i][j]) {
                    D_001B3CDC = j;
                    D_001B3CE0 = i;
                }
                func_09BD58(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_0027B0B8, 0, 0x40);
    D_0027B0B8[0] = 1.0f;
    D_001B3CE8 = 0;
    D_0027B0B8[5] = 1.0f;
    D_0027B0B8[10] = 1.0f;
    func_09BD58(0x44A, 0);
    func_0C1870();
    func_0C28B8(0);
}
