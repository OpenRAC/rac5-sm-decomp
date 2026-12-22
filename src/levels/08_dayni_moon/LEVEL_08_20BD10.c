/* RAC5 role
 * Symbol: func_20BD10
 * Name: MoveBySurfaceState
 * Kind: descriptive
 * Subsystem: Surface movement / State dispatch
 * Confidence: high
 * Behavior: Reads the state word at +0x40 of the movement record and passes
 *   all five arguments to the routine of that state: func_20B928 for 0,
 *   func_20B330 for 1 and func_20BB20 for 2 to 4. Returns the result of the
 *   routine, or 0 for any other state.
 * Evidence: func_20B330 snaps the object to a surface and writes 0 or 1 to
 *   the same state word. Its fourth argument is not read. The fifth receives
 *   two words of the contact. The class that owns the movement record is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20BD10; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08:0x20BD10 -- placement copy of LEVEL_01_1CF650.c: dispatches on the kind field at +0x40 to one of three helpers. */
extern int func_20B928(char *state, char *object, float *delta, void *config, int *contact);
extern int func_20B330(char *state, char *object, float *delta, void *config, int *contact);
extern int func_20BB20(char *state, char *object, float *delta, void *config, int *contact);

int func_20BD10(char *state, char *object, float *delta, void *config, int *contact)
{
    switch (*(int *)(state + 0x40)) {
    case 0:
        return func_20B928(state, object, delta, config, contact);
    case 1:
        return func_20B330(state, object, delta, config, contact);
    case 2:
    case 3:
    case 4:
        return func_20BB20(state, object, delta, config, contact);
    }
    return 0;
}
