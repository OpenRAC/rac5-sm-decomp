/* RAC5 role
 * Symbol: func_0022E0
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_11F990 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_00234F70 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x002310
 */
extern char D_00234F70[];
extern void func_11F990(float, float, float, void *);

void func_0022E0(void)
{
    func_11F990(20.0f, 30.0f, (1.0f / 25.0f), D_00234F70);
}
