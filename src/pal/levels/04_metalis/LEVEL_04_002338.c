/* RAC5 role
 * Symbol: func_002338
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_12D5B0 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_00246370 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x002368
 */
extern char D_00246370[];
extern void func_12D5B0(float, float, float, void *);

void func_002338(void)
{
    func_12D5B0(20.0f, 30.0f, (1.0f / 25.0f), D_00246370);
}
