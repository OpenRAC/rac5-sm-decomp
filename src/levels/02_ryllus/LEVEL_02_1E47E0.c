/* RAC5 role
 * Symbol: func_1E47E0
 * Name: MoveBySurfaceState
 * Kind: descriptive
 * Subsystem: Surface movement / State dispatch
 * Confidence: high
 * Behavior: Reads the state word at +0x40 of the movement record and passes
 *   all five arguments to the routine of that state: func_1E43F8 for 0,
 *   func_1E3E00 for 1 and func_1E45F0 for 2 to 4. Returns the result of the
 *   routine, or 0 for any other state.
 * Evidence: func_1E3E00 snaps the object to a surface and writes 0 or 1 to
 *   the same state word. Its fourth argument is not read. The fifth receives
 *   two words of the contact. The class that owns the movement record is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1E47E0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02:0x1E47E0 -- placement copy of LEVEL_01_1CF650.c: dispatches on the kind field at +0x40 to one of three helpers. */
extern int func_1E43F8(char *state, char *object, float *delta, void *config, int *contact);
extern int func_1E3E00(char *state, char *object, float *delta, void *config, int *contact);
extern int func_1E45F0(char *state, char *object, float *delta, void *config, int *contact);

int func_1E47E0(char *state, char *object, float *delta, void *config, int *contact)
{
    switch (*(int *)(state + 0x40)) {
    case 0:
        return func_1E43F8(state, object, delta, config, contact);
    case 1:
        return func_1E3E00(state, object, delta, config, contact);
    case 2:
    case 3:
    case 4:
        return func_1E45F0(state, object, delta, config, contact);
    }
    return 0;
}
