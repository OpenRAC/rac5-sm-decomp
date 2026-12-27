/* RAC5 role
 * Symbol: func_1FAAF8
 * Name: SendTorsoPathMessage
 * Kind: descriptive
 * Subsystem: Metalis / Vehicles
 * Confidence: medium
 * Behavior: Sends message 0x1D5 for a torso path record when its linked flag is set.
 *   Otherwise leaves the record alone.
 * Evidence: ClankElectroTorsoUpdate passes the path record before driving the actor.
 *   The ram and saw variants share the call, but the message meaning is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1FC050
 */
extern char D_001FC570[];
extern void func_0C0820(void *, void *, unsigned int, int, int);

void func_1FAAF8(char *record)
{
    char *sub = *(char **)(record + 0x58);

    if (*(int *)(sub + 0x40) != 0)
        func_0C0820(D_001FC570, record, 0xFFFFFFFFu, 2, 0x1d5);
}
