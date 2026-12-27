/* RAC5 role
 * Symbol: func_118308
 * Name: UpdateOverlayFade
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Raises the overlay intensity by two while the hold timer remains positive,
 *   then lowers it by six per frame. Queues the overlay even at zero.
 * Evidence: D_001B84DC is clamped to 0 through 255 before func_10E750 receives the draw
 *   callback func_118248.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x119540
 */
typedef struct {
    unsigned int count;
    int keys[32];
    int values[32];
} Table;

extern int D_001B84D8;
extern int D_001B84DC;
extern Table D_0026B9B8;

extern void func_118248(void);
extern int func_10E750(Table *table, int key, int value);

void func_118308(void)
{
    int max;

    if (D_001B84D8 != 0) {
        D_001B84D8 = D_001B84D8 - 1;
    }
    D_001B84DC = (D_001B84D8 == 0) ? D_001B84DC - 6 : D_001B84DC + 2;
    max = 0xFF;
    if (max < D_001B84DC) {
        D_001B84DC = max;
    }
    if (D_001B84DC < 0) {
        D_001B84DC = 0;
    }
    func_10E750(&D_0026B9B8, (int)func_118248, 0);
}
