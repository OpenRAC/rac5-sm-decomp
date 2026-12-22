/* RAC5 role
 * Symbol: func_017AB8
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x017AB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x017AB8 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_2082AC;
extern int func_025490(int category, int selector);
extern int func_0256E8(unsigned int category, int mode, int selector, int apply);

void func_017AB8(void)
{
    func_0256E8(2, 1, -1, (unsigned char)(func_025490(2, -1) ^ 1));
    func_0256E8(4, 1, -1, (unsigned char)(func_025490(4, -1) ^ 1));
    func_0256E8(16, 1, -1, (unsigned char)(func_025490(16, -1) ^ 1));

    switch (D_2082AC->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_0256E8(17, 1, -1, (unsigned char)(func_025490(17, -1) ^ 1));
        break;
    case 7:
        func_0256E8(17, 1, -1, (unsigned char)(func_025490(17, -1) ^ 1));
        break;
    }
}
