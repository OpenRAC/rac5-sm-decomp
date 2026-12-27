/* RAC5 role
 * Symbol: func_0EA820
 * Name: UpdateOverlayFade
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Raises the overlay intensity by two while the hold timer remains positive,
 *   then lowers it by six per frame. Queues the overlay even at zero.
 * Evidence: D_0011AB7C is clamped to 0 through 255 before func_0E1538 receives the draw
 *   callback func_0EA760.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0EB9F8
 */
typedef struct {
    unsigned int count;
    int keys[32];
    int values[32];
} Table;

extern int D_0011AB78;
extern int D_0011AB7C;
extern Table D_0018F1F8;

extern void func_0EA760(void);
extern int func_0E1538(Table *table, int key, int value);

void func_0EA820(void)
{
    int max;

    if (D_0011AB78 != 0) {
        D_0011AB78 = D_0011AB78 - 1;
    }
    D_0011AB7C = (D_0011AB78 == 0) ? D_0011AB7C - 6 : D_0011AB7C + 2;
    max = 0xFF;
    if (max < D_0011AB7C) {
        D_0011AB7C = max;
    }
    if (D_0011AB7C < 0) {
        D_0011AB7C = 0;
    }
    func_0E1538(&D_0018F1F8, (int)func_0EA760, 0);
}
