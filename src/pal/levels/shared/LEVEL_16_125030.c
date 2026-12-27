/* RAC5 role
 * Symbol: func_125030
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Updates the first two option rows from the axis direction and the second
 *   toggle.
 * Evidence: func_124BB0 changes these fields. A direction of -1 selects 0x1612 over
 *   0x1611 and the toggle selects 0x1618 or 0x1619.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x126270
 */
typedef struct {
    int **base;
    unsigned int count;
} Set;

typedef struct {
    unsigned char pad[0x24];
    int alternate_second;
    float alternate_first;
} Selection;

extern Set D_001BD3F8;
extern Selection *D_001A1AB4;
extern int func_0A8990(Set *set, unsigned int index, int stride, int value, int flag);

void func_125030(void)
{
    Set *set = &D_001BD3F8;
    func_0A8990(set, 0, 1, D_001A1AB4->alternate_first == -1.0f ? 0x1612 : 0x1611, 0);
    func_0A8990(set, 1, 1, D_001A1AB4->alternate_second ? 0x1618 : 0x1619, 0);
}
