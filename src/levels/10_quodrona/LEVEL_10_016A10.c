/* RAC5 role
 * Symbol: func_016A10
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x016A10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x016A10 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1FCFAC;
extern int func_024830(int category, int selector);
extern int func_024A88(unsigned int category, int mode, int selector, int apply);

void func_016A10(void)
{
    func_024A88(2, 1, -1, (unsigned char)(func_024830(2, -1) ^ 1));
    func_024A88(4, 1, -1, (unsigned char)(func_024830(4, -1) ^ 1));
    func_024A88(16, 1, -1, (unsigned char)(func_024830(16, -1) ^ 1));

    switch (D_1FCFAC->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_024A88(17, 1, -1, (unsigned char)(func_024830(17, -1) ^ 1));
        break;
    case 7:
        func_024A88(17, 1, -1, (unsigned char)(func_024830(17, -1) ^ 1));
        break;
    }
}
