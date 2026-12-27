/* RAC5 role
 * Symbol: func_002128
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_101948 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_001DA9F0 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x002128
 */
extern char D_001DA9F0[];
extern void func_101948(float, float, float, void *);

void func_002128(void)
{
    func_101948(20.0f, 30.0f, (1.0f / 25.0f), D_001DA9F0);
}
