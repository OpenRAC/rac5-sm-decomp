/* RAC5 role
 * Symbol: func_184FA8
 * Name: MoveBySurfaceState
 * Kind: descriptive
 * Subsystem: Surface movement / State dispatch
 * Confidence: high
 * Behavior: Reads the state word at +0x40 of the movement record and passes
 *   all five arguments to the routine of that state: func_184BC0 for 0,
 *   func_1845C8 for 1 and func_184DB8 for 2 to 4. Returns the result of the
 *   routine, or 0 for any other state.
 * Evidence: func_1845C8 snaps the object to a surface and writes 0 or 1 to
 *   the same state word. Its fourth argument is not read. The fifth receives
 *   two words of the contact. The class that owns the movement record is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x184FA8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_19:0x184FA8 -- placement copy of LEVEL_01_1CF650.c: dispatches on the kind field at +0x40 to one of three helpers. */
extern int func_184BC0(char *state, char *object, float *delta, void *config, int *contact);
extern int func_1845C8(char *state, char *object, float *delta, void *config, int *contact);
extern int func_184DB8(char *state, char *object, float *delta, void *config, int *contact);

int func_184FA8(char *state, char *object, float *delta, void *config, int *contact)
{
    switch (*(int *)(state + 0x40)) {
    case 0:
        return func_184BC0(state, object, delta, config, contact);
    case 1:
        return func_1845C8(state, object, delta, config, contact);
    case 2:
    case 3:
    case 4:
        return func_184DB8(state, object, delta, config, contact);
    }
    return 0;
}
