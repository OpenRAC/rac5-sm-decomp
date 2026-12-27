/* RAC5 role
 * Symbol: func_144A28
 * Name: CreateChainBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Requests a priority slot and returns its handle. On success links the beam
 *   to the target, initializes the endpoints and sets mode three with life 12.
 * Evidence: func_171758 uses this for a chain strike. func_073440 supplies the target
 *   point for func_05DCE0.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x145CF8
 */
extern int func_144AE8(float value);
extern int func_144CD8(int handle);
extern void func_073440(int a, int b, int c, int d);
extern void func_05DCE0(int a, int b, int c, int d, int e);
extern char D_001BEAB8[];
extern char D_001D43B0[];

int func_144A28(int param_1, int param_2)
{
    int ret;
    int obj;

    ret = func_144AE8(1.0f);
    obj = func_144CD8(ret);
    if (obj != 0) {
        *(int *)(obj + 0x44) = param_2;
        func_073440(param_2, obj + 0x48, 0, 0);
        *(void **)(obj + 0x40) = D_001BEAB8;
        func_05DCE0(obj + 4, (int)D_001BEAB8, param_1, obj + 0x48,
                      (int)D_001D43B0);
        *(int *)(obj + 0x68) = 3;
        *(float *)(obj + 0x60) = 12.0f;
    }
    return ret;
}
