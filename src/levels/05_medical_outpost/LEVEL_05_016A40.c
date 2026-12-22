/* RAC5 role
 * Symbol: func_016A40
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x016A40; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x016A40 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1E332C;
extern int func_023E60(int category, int selector);
extern int func_0240B8(unsigned int category, int mode, int selector, int apply);

void func_016A40(void)
{
    func_0240B8(2, 1, -1, (unsigned char)(func_023E60(2, -1) ^ 1));
    func_0240B8(4, 1, -1, (unsigned char)(func_023E60(4, -1) ^ 1));
    func_0240B8(16, 1, -1, (unsigned char)(func_023E60(16, -1) ^ 1));

    switch (D_1E332C->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_0240B8(17, 1, -1, (unsigned char)(func_023E60(17, -1) ^ 1));
        break;
    case 7:
        func_0240B8(17, 1, -1, (unsigned char)(func_023E60(17, -1) ^ 1));
        break;
    }
}
