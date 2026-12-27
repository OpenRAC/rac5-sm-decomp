/* RAC5 role
 * Symbol: func_002558
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_11F8E8 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_002469F0 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x002588
 */
extern char D_002469F0[];
extern void func_11F8E8(float, float, float, void *);

void func_002558(void)
{
    func_11F8E8(20.0f, 30.0f, (1.0f / 25.0f), D_002469F0);
}
