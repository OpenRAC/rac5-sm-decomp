/* RAC5 role
 * Symbol: func_166988
 * Name: CreateChainBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Requests a priority slot and returns its handle. On success links the beam
 *   to the target, initializes the endpoints and sets mode three with life 12.
 * Evidence: func_1BE020 uses this for a chain strike. func_080590 supplies the target
 *   point for func_06C860.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x167CD0
 */
extern int func_166A48(float value);
extern int func_166C38(int handle);
extern void func_080590(int a, int b, int c, int d);
extern void func_06C860(int a, int b, int c, int d, int e);
extern char D_0021FD68[];
extern char D_00239608[];

int func_166988(int param_1, int param_2)
{
    int ret;
    int obj;

    ret = func_166A48(1.0f);
    obj = func_166C38(ret);
    if (obj != 0) {
        *(int *)(obj + 0x44) = param_2;
        func_080590(param_2, obj + 0x48, 0, 0);
        *(void **)(obj + 0x40) = D_0021FD68;
        func_06C860(obj + 4, (int)D_0021FD68, param_1, obj + 0x48,
                      (int)D_00239608);
        *(int *)(obj + 0x68) = 3;
        *(float *)(obj + 0x60) = 12.0f;
    }
    return ret;
}
