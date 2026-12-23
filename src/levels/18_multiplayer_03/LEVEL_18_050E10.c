/* RAC5 role
 * Symbol: func_050E10
 * Name: SelectGrindRailRecord
 * Kind: inferred
 * Subsystem: Player / Grind rail
 * Confidence: low
 * Behavior: Selects the record that belongs to the rail the player grinds
 *   on. When enabled it looks the record up and keeps its value in the player
 *   record, otherwise it clears that value. A set value is then split into two
 *   numbers by func_1249E8, and both, or two zeros, go to func_050E08.
 * Evidence: func_050CF0 returns the record of a rail or null. func_1249E8
 *   and func_050E08 do nothing in this module. LEVEL_01:0x0599E0, the grind
 *   rail movement, calls it with the player and the rail. What the two numbers
 *   control is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x050E10; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x050E10 */
extern char *func_050CF0(void *);
extern void func_1249E8(int, int *, int *);
extern void func_050E08(int, int);

void func_050E10(char *record, void *source, int enabled)
{
    int current;
    int values[2];
    if (enabled) {
        char *result = func_050CF0(source);
        if (result != 0) {
            *(int *)(record + 0xce8) = *(int *)(result + 4);
        }
    } else {
        *(int *)(record + 0xce8) = 0;
    }
    current = *(int *)(record + 0xce8);
    if (current != 0) {
        int hi;
        func_1249E8(current, &values[0], &values[1]);
        hi = values[1];
        func_050E08(values[0], hi);
    } else {
        func_050E08(0, 0);
    }
}
