/* RAC5 role
 * Symbol: func_118CB0
 * Name: UpdateOverlayFade
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Raises the overlay intensity by two while the hold timer remains positive,
 *   then lowers it by six per frame. Queues the overlay even at zero.
 * Evidence: D_001B9654 is clamped to 0 through 255 before func_10EDF0 receives the draw
 *   callback func_118BF0.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x119EE8
 */
typedef struct {
    unsigned int count;
    int keys[32];
    int values[32];
} Table;

extern int D_001B9650;
extern int D_001B9654;
extern Table D_0026BB38;

extern void func_118BF0(void);
extern int func_10EDF0(Table *table, int key, int value);

void func_118CB0(void)
{
    int max;

    if (D_001B9650 != 0) {
        D_001B9650 = D_001B9650 - 1;
    }
    D_001B9654 = (D_001B9650 == 0) ? D_001B9654 - 6 : D_001B9654 + 2;
    max = 0xFF;
    if (max < D_001B9654) {
        D_001B9654 = max;
    }
    if (D_001B9654 < 0) {
        D_001B9654 = 0;
    }
    func_10EDF0(&D_0026BB38, (int)func_118BF0, 0);
}
