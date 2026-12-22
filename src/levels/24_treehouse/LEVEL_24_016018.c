/* RAC5 role
 * Symbol: func_016018
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x016018; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x016018 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1C4C2C;
extern int func_022CA0(int category, int selector);
extern int func_022EA0(unsigned int category, int mode, int selector, int apply);

void func_016018(void)
{
    func_022EA0(2, 1, -1, (unsigned char)(func_022CA0(2, -1) ^ 1));
    func_022EA0(4, 1, -1, (unsigned char)(func_022CA0(4, -1) ^ 1));
    func_022EA0(16, 1, -1, (unsigned char)(func_022CA0(16, -1) ^ 1));

    switch (D_1C4C2C->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_022EA0(17, 1, -1, (unsigned char)(func_022CA0(17, -1) ^ 1));
        break;
    case 7:
        func_022EA0(17, 1, -1, (unsigned char)(func_022CA0(17, -1) ^ 1));
        break;
    }
}
