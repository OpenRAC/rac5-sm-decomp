/* RAC5 role
 * Symbol: func_143680
 * Name: CreateChainBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Requests a priority slot and returns its handle. On success links the beam
 *   to the target, initializes the endpoints and sets mode three with life 12.
 * Evidence: func_1775D0 uses this for a chain strike. func_0729A8 supplies the target
 *   point for func_05D3D0.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x144950
 */
extern int func_143740(float value);
extern int func_143930(int handle);
extern void func_0729A8(int a, int b, int c, int d);
extern void func_05D3D0(int a, int b, int c, int d, int e);
extern char D_001BEDC8[];
extern char D_001D46B8[];

int func_143680(int param_1, int param_2)
{
    int ret;
    int obj;

    ret = func_143740(1.0f);
    obj = func_143930(ret);
    if (obj != 0) {
        *(int *)(obj + 0x44) = param_2;
        func_0729A8(param_2, obj + 0x48, 0, 0);
        *(void **)(obj + 0x40) = D_001BEDC8;
        func_05D3D0(obj + 4, (int)D_001BEDC8, param_1, obj + 0x48,
                      (int)D_001D46B8);
        *(int *)(obj + 0x68) = 3;
        *(float *)(obj + 0x60) = 12.0f;
    }
    return ret;
}
