/* RAC5 role
 * Symbol: func_12AE18
 * Name: Blaster_Deactivate
 * Kind: descriptive
 * Subsystem: Multiplayer / Blaster
 * Confidence: high
 * Behavior: Ends the blaster object. Releases the embedded block at 0x8C of
 *   the state with func_107CF0 and shuts down the linked object, ending it at
 *   once when it is already marked.
 * Evidence: The class table names this callback Blaster::deactivate.
 *   func_06F008 shuts an object down and func_06F0E8 ends it when flag 2 or 4
 *   is set. The use of the embedded block was not read here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x12AE18; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x12AE18 */
extern void func_107CF0();
extern void func_06F008(char *a0, int a1);
extern void func_06F0E8(char *record);

void func_12AE18(char *o)
{
    char *s = *(char **)(o + 0x58);

    func_107CF0(s + 0x8C);
    s = *(char **)(s + 0xC);
    if (s != 0) {
        func_06F008(s, 1);
        if ((*(unsigned int *)(s + 0x64) & 6) != 0) {
            func_06F0E8(s);
        }
    }
}
