/* RAC5 role
 * Symbol: func_117330
 * Name: UpdateOverlayFade
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Raises the overlay intensity by two while the hold timer remains positive,
 *   then lowers it by six per frame. Queues the overlay even at zero.
 * Evidence: D_001B995C is clamped to 0 through 255 before func_10D400 receives the draw
 *   callback func_117270.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x118568
 */
typedef struct {
    unsigned int count;
    int keys[32];
    int values[32];
} Table;

extern int D_001B9958;
extern int D_001B995C;
extern Table D_0026BD38;

extern void func_117270(void);
extern int func_10D400(Table *table, int key, int value);

void func_117330(void)
{
    int max;

    if (D_001B9958 != 0) {
        D_001B9958 = D_001B9958 - 1;
    }
    D_001B995C = (D_001B9958 == 0) ? D_001B995C - 6 : D_001B995C + 2;
    max = 0xFF;
    if (max < D_001B995C) {
        D_001B995C = max;
    }
    if (D_001B995C < 0) {
        D_001B995C = 0;
    }
    func_10D400(&D_0026BD38, (int)func_117270, 0);
}
