/* RAC5 role
 * Symbol: func_0022A0
 * Name: InitCameraFilter
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Build the camera filter matrix for a 1/25 s step with parameters 20 and 30.
 * Evidence: func_0FB390 computes a damped system matrix. AdvancePoseRing uses all four
 *   entries of D_0017D770 to update the filter value and speed.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0022D0
 */
extern char D_0017D770[];
extern void func_0FB390(float, float, float, void *);

void func_0022A0(void)
{
    func_0FB390(20.0f, 30.0f, (1.0f / 25.0f), D_0017D770);
}
