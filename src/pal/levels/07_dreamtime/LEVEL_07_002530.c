/* RAC5 role
 * Symbol: func_002530
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_124970 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_00241470 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x002560
 */
extern char D_00241470[];
extern void func_124970(float, float, float, void *);

void func_002530(void)
{
    func_124970(20.0f, 30.0f, (1.0f / 25.0f), D_00241470);
}
