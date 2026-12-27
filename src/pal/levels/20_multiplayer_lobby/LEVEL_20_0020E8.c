/* RAC5 role
 * Symbol: func_0020E8
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_0DA1F0 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_001321F0 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0020E8
 */
extern char D_001321F0[];
extern void func_0DA1F0(float, float, float, void *);

void func_0020E8(void)
{
    func_0DA1F0(20.0f, 30.0f, (1.0f / 25.0f), D_001321F0);
}
