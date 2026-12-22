/* RAC5 role
 * Symbol: func_0161E0
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0161E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0161E0 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1C73AC;
extern int func_022F68(int category, int selector);
extern int func_023168(unsigned int category, int mode, int selector, int apply);

void func_0161E0(void)
{
    func_023168(2, 1, -1, (unsigned char)(func_022F68(2, -1) ^ 1));
    func_023168(4, 1, -1, (unsigned char)(func_022F68(4, -1) ^ 1));
    func_023168(16, 1, -1, (unsigned char)(func_022F68(16, -1) ^ 1));

    switch (D_1C73AC->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_023168(17, 1, -1, (unsigned char)(func_022F68(17, -1) ^ 1));
        break;
    case 7:
        func_023168(17, 1, -1, (unsigned char)(func_022F68(17, -1) ^ 1));
        break;
    }
}
