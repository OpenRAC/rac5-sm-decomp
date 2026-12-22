/* RAC5 role
 * Symbol: func_188210
 * Name: MoveBySurfaceState
 * Kind: descriptive
 * Subsystem: Surface movement / State dispatch
 * Confidence: high
 * Behavior: Reads the state word at +0x40 of the movement record and passes
 *   all five arguments to the routine of that state: func_187E28 for 0,
 *   func_187830 for 1 and func_188020 for 2 to 4. Returns the result of the
 *   routine, or 0 for any other state.
 * Evidence: func_187830 snaps the object to a surface and writes 0 or 1 to
 *   the same state word. Its fourth argument is not read. The fifth receives
 *   two words of the contact. The class that owns the movement record is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x188210; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_16:0x188210 -- placement copy of LEVEL_01_1CF650.c: dispatches on the kind field at +0x40 to one of three helpers. */
extern int func_187E28(char *state, char *object, float *delta, void *config, int *contact);
extern int func_187830(char *state, char *object, float *delta, void *config, int *contact);
extern int func_188020(char *state, char *object, float *delta, void *config, int *contact);

int func_188210(char *state, char *object, float *delta, void *config, int *contact)
{
    switch (*(int *)(state + 0x40)) {
    case 0:
        return func_187E28(state, object, delta, config, contact);
    case 1:
        return func_187830(state, object, delta, config, contact);
    case 2:
    case 3:
    case 4:
        return func_188020(state, object, delta, config, contact);
    }
    return 0;
}
