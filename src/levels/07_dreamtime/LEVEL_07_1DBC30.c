/* RAC5 role
 * Symbol: func_1DBC30
 * Name: MoveBySurfaceState
 * Kind: descriptive
 * Subsystem: Surface movement / State dispatch
 * Confidence: high
 * Behavior: Reads the state word at +0x40 of the movement record and passes
 *   all five arguments to the routine of that state: func_1DB848 for 0,
 *   func_1DB250 for 1 and func_1DBA40 for 2 to 4. Returns the result of the
 *   routine, or 0 for any other state.
 * Evidence: func_1DB250 snaps the object to a surface and writes 0 or 1 to
 *   the same state word. Its fourth argument is not read. The fifth receives
 *   two words of the contact. The class that owns the movement record is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1DBC30; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07:0x1DBC30 -- placement copy of LEVEL_01_1CF650.c: dispatches on the kind field at +0x40 to one of three helpers. */
extern int func_1DB848(char *state, char *object, float *delta, void *config, int *contact);
extern int func_1DB250(char *state, char *object, float *delta, void *config, int *contact);
extern int func_1DBA40(char *state, char *object, float *delta, void *config, int *contact);

int func_1DBC30(char *state, char *object, float *delta, void *config, int *contact)
{
    switch (*(int *)(state + 0x40)) {
    case 0:
        return func_1DB848(state, object, delta, config, contact);
    case 1:
        return func_1DB250(state, object, delta, config, contact);
    case 2:
    case 3:
    case 4:
        return func_1DBA40(state, object, delta, config, contact);
    }
    return 0;
}
