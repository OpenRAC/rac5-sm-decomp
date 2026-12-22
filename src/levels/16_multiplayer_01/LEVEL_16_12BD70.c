/* RAC5 role
 * Symbol: func_12BD70
 * Name: Blaster_Deactivate
 * Kind: descriptive
 * Subsystem: Multiplayer / Blaster
 * Confidence: high
 * Behavior: Ends the blaster object. Releases the embedded block at 0x8C of
 *   the state with func_109040 and shuts down the linked object, ending it at
 *   once when it is already marked.
 * Evidence: The class table names this callback Blaster::deactivate.
 *   func_06F940 shuts an object down and func_06FA20 ends it when flag 2 or 4
 *   is set. The use of the embedded block was not read here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x12BD70; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x12BD70 */
extern void func_109040();
extern void func_06F940(char *a0, int a1);
extern void func_06FA20(char *record);

void func_12BD70(char *o)
{
    char *s = *(char **)(o + 0x58);

    func_109040(s + 0x8C);
    s = *(char **)(s + 0xC);
    if (s != 0) {
        func_06F940(s, 1);
        if ((*(unsigned int *)(s + 0x64) & 6) != 0) {
            func_06FA20(s);
        }
    }
}
