/* RAC5 role
 * Symbol: func_12C998
 * Name: Blaster_Deactivate
 * Kind: descriptive
 * Subsystem: Multiplayer / Blaster
 * Confidence: high
 * Behavior: Ends the blaster object. Releases the embedded block at 0x8C of
 *   the state with func_1096E0 and shuts down the linked object, ending it at
 *   once when it is already marked.
 * Evidence: The class table names this callback Blaster::deactivate.
 *   func_06F9A8 shuts an object down and func_06FA88 ends it when flag 2 or 4
 *   is set. The use of the embedded block was not read here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x12C998; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x12C998 */
extern void func_1096E0();
extern void func_06F9A8(char *a0, int a1);
extern void func_06FA88(char *record);

void func_12C998(char *o)
{
    char *s = *(char **)(o + 0x58);

    func_1096E0(s + 0x8C);
    s = *(char **)(s + 0xC);
    if (s != 0) {
        func_06F9A8(s, 1);
        if ((*(unsigned int *)(s + 0x64) & 6) != 0) {
            func_06FA88(s);
        }
    }
}
