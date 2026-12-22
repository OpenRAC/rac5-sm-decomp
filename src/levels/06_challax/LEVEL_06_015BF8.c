/* RAC5 role
 * Symbol: func_015BF8
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x015BF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x015BF8 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1E2EAC;
extern int func_0235D0(int category, int selector);
extern int func_023828(unsigned int category, int mode, int selector, int apply);

void func_015BF8(void)
{
    func_023828(2, 1, -1, (unsigned char)(func_0235D0(2, -1) ^ 1));
    func_023828(4, 1, -1, (unsigned char)(func_0235D0(4, -1) ^ 1));
    func_023828(16, 1, -1, (unsigned char)(func_0235D0(16, -1) ^ 1));

    switch (D_1E2EAC->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_023828(17, 1, -1, (unsigned char)(func_0235D0(17, -1) ^ 1));
        break;
    case 7:
        func_023828(17, 1, -1, (unsigned char)(func_0235D0(17, -1) ^ 1));
        break;
    }
}
