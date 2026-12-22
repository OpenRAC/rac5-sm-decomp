/* RAC5 role
 * Symbol: func_0173A8
 * Name: UpdateOptionCategories
 * Kind: inferred
 * Subsystem: Options
 * Confidence: medium
 * Behavior: Updates the three fixed option categories, and category 17 for
 *   the modes 5 and 7.
 * Evidence: Its case table has 8 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0173A8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0173A8 */
typedef struct {
    unsigned char unknown_00[0x1c6c];
    unsigned int id;
} GameState;

extern GameState *D_1F3FAC;
extern int func_024EC8(int category, int selector);
extern int func_025120(unsigned int category, int mode, int selector, int apply);

void func_0173A8(void)
{
    func_025120(2, 1, -1, (unsigned char)(func_024EC8(2, -1) ^ 1));
    func_025120(4, 1, -1, (unsigned char)(func_024EC8(4, -1) ^ 1));
    func_025120(16, 1, -1, (unsigned char)(func_024EC8(16, -1) ^ 1));

    switch (D_1F3FAC->id) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 9:
    case 10:
        break;
    case 5:
        func_025120(17, 1, -1, (unsigned char)(func_024EC8(17, -1) ^ 1));
        break;
    case 7:
        func_025120(17, 1, -1, (unsigned char)(func_024EC8(17, -1) ^ 1));
        break;
    }
}
