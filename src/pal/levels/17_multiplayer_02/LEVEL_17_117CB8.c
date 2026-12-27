/* RAC5 role
 * Symbol: func_117CB8
 * Name: UpdateOverlayFade
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Raises the overlay intensity by two while the hold timer remains positive,
 *   then lowers it by six per frame. Queues the overlay even at zero.
 * Evidence: D_001ABAD4 is clamped to 0 through 255 before func_10DCC8 receives the draw
 *   callback func_117BF8.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x118EF0
 */
typedef struct {
    unsigned int count;
    int keys[32];
    int values[32];
} Table;

extern int D_001ABAD0;
extern int D_001ABAD4;
extern Table D_0025CCB8;

extern void func_117BF8(void);
extern int func_10DCC8(Table *table, int key, int value);

void func_117CB8(void)
{
    int max;

    if (D_001ABAD0 != 0) {
        D_001ABAD0 = D_001ABAD0 - 1;
    }
    D_001ABAD4 = (D_001ABAD0 == 0) ? D_001ABAD4 - 6 : D_001ABAD4 + 2;
    max = 0xFF;
    if (max < D_001ABAD4) {
        D_001ABAD4 = max;
    }
    if (D_001ABAD4 < 0) {
        D_001ABAD4 = 0;
    }
    func_10DCC8(&D_0025CCB8, (int)func_117BF8, 0);
}
