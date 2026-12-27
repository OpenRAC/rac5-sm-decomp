/* RAC5 role
 * Symbol: func_002550
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_132880 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_0027ADF0 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x002580
 */
extern char D_0027ADF0[];
extern void func_132880(float, float, float, void *);

void func_002550(void)
{
    func_132880(20.0f, 30.0f, (1.0f / 25.0f), D_0027ADF0);
}
