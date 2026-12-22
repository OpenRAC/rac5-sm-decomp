/* RAC5 role
 * Symbol: func_014098
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x014098; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x014098 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_15332C;
extern int func_01FD00(int category, int selector);
extern int func_01FF00(unsigned int category, int mode, int selector, int apply);

void func_014098(void)
{
    func_01FF00(2, 1, -1, (unsigned char)(func_01FD00(2, -1) ^ 1));
    func_01FF00(4, 1, -1, (unsigned char)(func_01FD00(4, -1) ^ 1));
    func_01FF00(16, 1, -1, (unsigned char)(func_01FD00(16, -1) ^ 1));

    switch (D_15332C->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_01FF00(17, 1, -1, (unsigned char)(func_01FD00(17, -1) ^ 1));
        break;
    case 7:
        func_01FF00(17, 1, -1, (unsigned char)(func_01FD00(17, -1) ^ 1));
        break;
    }
}
