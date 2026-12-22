/* RAC5 role
 * Symbol: func_013C68
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x013C68, LEVEL_21.REL + 0x013C68; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x013C68 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_148C2C;
extern int func_01F230(int category, int selector);
extern int func_01F430(unsigned int category, int mode, int selector, int apply);

void func_013C68(void)
{
    func_01F430(2, 1, -1, (unsigned char)(func_01F230(2, -1) ^ 1));
    func_01F430(4, 1, -1, (unsigned char)(func_01F230(4, -1) ^ 1));
    func_01F430(16, 1, -1, (unsigned char)(func_01F230(16, -1) ^ 1));

    switch (D_148C2C->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_01F430(17, 1, -1, (unsigned char)(func_01F230(17, -1) ^ 1));
        break;
    case 7:
        func_01F430(17, 1, -1, (unsigned char)(func_01F230(17, -1) ^ 1));
        break;
    }
}
