/* RAC5 role
 * Symbol: func_002088
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_0E6400 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_00173CF0 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x002088
 */
extern char D_00173CF0[];
extern void func_0E6400(float, float, float, void *);

void func_002088(void)
{
    func_0E6400(20.0f, 30.0f, (1.0f / 25.0f), D_00173CF0);
}
