/* RAC5 role
 * Symbol: MEMCARD_SetErrorIfWeStartedOperationFlow__Fv
 * Name: MEMCARD_SetErrorIfWeStartedOperationFlow
 * Kind: recovered
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Clears the active operation flag and reports whether entering
 *   error 3 succeeded. Returns zero when no operation was active.
 * Evidence: The PAL boot symbol table names this function. The flag
 *   guards the call to MC_SetError__Fi.
 * Scope: SCES_550.19, BOOT 0x01E633C8, one placement
 */

extern unsigned char memcard_opFlowStarted;
extern int MC_SetError__Fi(int error);

int MEMCARD_SetErrorIfWeStartedOperationFlow__Fv(void) {
    if (memcard_opFlowStarted != 0) {
        memcard_opFlowStarted = 0;
        if (MC_SetError__Fi(3))
            return 1;
    }
    return 0;
}
