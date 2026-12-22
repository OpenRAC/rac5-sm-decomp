/* RAC5 role
 * Symbol: func_0167B8
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0167B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0167B8 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1DDDAC;
extern int func_0241C0(int category, int selector);
extern int func_024418(unsigned int category, int mode, int selector, int apply);

void func_0167B8(void)
{
    func_024418(2, 1, -1, (unsigned char)(func_0241C0(2, -1) ^ 1));
    func_024418(4, 1, -1, (unsigned char)(func_0241C0(4, -1) ^ 1));
    func_024418(16, 1, -1, (unsigned char)(func_0241C0(16, -1) ^ 1));

    switch (D_1DDDAC->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_024418(17, 1, -1, (unsigned char)(func_0241C0(17, -1) ^ 1));
        break;
    case 7:
        func_024418(17, 1, -1, (unsigned char)(func_0241C0(17, -1) ^ 1));
        break;
    }
}
