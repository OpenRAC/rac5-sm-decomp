/* RAC5 role
 * Symbol: func_05B320
 * Name: SelectGrindRailRecord
 * Kind: inferred
 * Subsystem: Player / Grind rail
 * Confidence: low
 * Behavior: Selects the record that belongs to the rail the player grinds
 *   on. When enabled it looks the record up and keeps its value in the player
 *   record, otherwise it clears that value. A set value is then split into two
 *   numbers by func_142308, and both, or two zeros, go to func_05B318.
 * Evidence: func_05B200 returns the record of a rail or null. func_142308
 *   and func_05B318 do nothing in this module. LEVEL_01:0x0599E0, the grind
 *   rail movement, calls it with the player and the rail. What the two numbers
 *   control is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x05B320; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x05B320 */
extern char *func_05B200(void *);
extern void func_142308(int, int *, int *);
extern void func_05B318(int, int);

void func_05B320(char *record, void *source, int enabled)
{
    int current;
    int values[2];
    if (enabled) {
        char *result = func_05B200(source);
        if (result != 0) {
            *(int *)(record + 0xce8) = *(int *)(result + 4);
        }
    } else {
        *(int *)(record + 0xce8) = 0;
    }
    current = *(int *)(record + 0xce8);
    if (current != 0) {
        int hi;
        func_142308(current, &values[0], &values[1]);
        hi = values[1];
        func_05B318(values[0], hi);
    } else {
        func_05B318(0, 0);
    }
}
