/* RAC5 role
 * Symbol: func_0CDC38
 * Name: ResetWeaponGridView
 * Kind: inferred
 * Subsystem: Menu / Selection grid
 * Confidence: medium
 * Behavior: Resets the menu's transform matrix from the template D_001E8B40
 *   with ones on the diagonal and a translation of 0.115 on x, and clears the
 *   current selection. When D_001CD688 holds an id, it searches the 3 by 5 id
 *   table, stores the matching column and row, and disables the 15 table
 *   entries that start at 0x45D. It then sets D_002F8B78 to an identity-like
 *   matrix, disables entry 0x44A and refreshes the selected cell.
 * Evidence: func_0A7ED0 sets or clears an enable bit of a table entry by
 *   index, and func_0CDB28 updates the globals of the selected cell from the
 *   same id table. That the ids are weapons is only inferred.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CDC38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CDC38 */
extern float D_001E8B40[];
extern float D_002F8BB8[];
extern float D_002F8B78[];
extern int D_002F8BF8;
extern void *D_001D5634;
extern int D_001D5630;
extern int D_001D562C;
extern int D_001CD688;
extern int D_001D55E8[3][5];
extern char D_001D5638;
extern int func_0A7ED0(unsigned int index, int enable);
extern void func_0CCAE0(void);
extern void func_0CDB28(void *s);
extern void *memset(void *p, int c, unsigned int n);

void func_0CDC38(void)
{
    unsigned int i;
    unsigned int j;

    D_002F8BB8[5] = 1.0f;
    D_002F8BB8[14] = 0.0f;
    D_002F8BF8 = 0;
    D_001D5634 = 0;
    D_002F8BB8[8] = D_001E8B40[8];
    D_002F8BB8[9] = D_001E8B40[9];
    D_002F8BB8[11] = D_001E8B40[11];
    D_002F8BB8[1] = D_001E8B40[1];
    D_002F8BB8[2] = D_001E8B40[2];
    D_002F8BB8[3] = D_001E8B40[3];
    D_002F8BB8[4] = D_001E8B40[4];
    D_002F8BB8[6] = D_001E8B40[6];
    D_002F8BB8[7] = D_001E8B40[7];
    D_002F8BB8[13] = 0.0f;
    D_001D562C = -1;
    D_002F8BB8[15] = D_001E8B40[15];
    D_002F8BB8[0] = 1.0f;
    D_002F8BB8[10] = 1.0f;
    D_001D5630 = -1;
    D_002F8BB8[12] = 0.115f;
    if (D_001CD688) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 5; j++) {
                if (D_001CD688 == D_001D55E8[i][j]) {
                    D_001D562C = j;
                    D_001D5630 = i;
                }
                func_0A7ED0(j + (long)(i * 5 + 0x45D), 0);
            }
        }
    }
    memset(D_002F8B78, 0, 0x40);
    D_002F8B78[0] = 1.0f;
    D_001D5638 = 0;
    D_002F8B78[5] = 1.0f;
    D_002F8B78[10] = 1.0f;
    func_0A7ED0(0x44A, 0);
    func_0CCAE0();
    func_0CDB28(0);
}
