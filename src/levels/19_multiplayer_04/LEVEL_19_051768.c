/* RAC5 role
 * Symbol: func_051768
 * Name: SelectGrindRailRecord
 * Kind: inferred
 * Subsystem: Player / Grind rail
 * Confidence: low
 * Behavior: Selects the record that belongs to the rail the player grinds
 *   on. When enabled it looks the record up and keeps its value in the player
 *   record, otherwise it clears that value. A set value is then split into two
 *   numbers by func_126270, and both, or two zeros, go to func_051760.
 * Evidence: func_051648 returns the record of a rail or null. func_126270
 *   and func_051760 do nothing in this module. LEVEL_01:0x0599E0, the grind
 *   rail movement, calls it with the player and the rail. What the two numbers
 *   control is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x051768; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x051768 */
extern char *func_051648(void *);
extern void func_126270(int, int *, int *);
extern void func_051760(int, int);

void func_051768(char *record, void *source, int enabled)
{
    int current;
    int values[2];
    if (enabled) {
        char *result = func_051648(source);
        if (result != 0) {
            *(int *)(record + 0xce8) = *(int *)(result + 4);
        }
    } else {
        *(int *)(record + 0xce8) = 0;
    }
    current = *(int *)(record + 0xce8);
    if (current != 0) {
        int hi;
        func_126270(current, &values[0], &values[1]);
        hi = values[1];
        func_051760(values[0], hi);
    } else {
        func_051760(0, 0);
    }
}
