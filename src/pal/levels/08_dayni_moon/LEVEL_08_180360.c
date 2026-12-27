/* RAC5 role
 * Symbol: func_180360
 * Name: CreateChainBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Requests a priority slot and returns its handle. On success links the beam
 *   to the target, initializes the endpoints and sets mode three with life 12.
 * Evidence: func_1DF5C0 uses this for a chain strike. func_088720 supplies the target
 *   point for func_073720.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x181698
 */
extern int func_180420(float value);
extern int func_180610(int handle);
extern void func_088720(int a, int b, int c, int d);
extern void func_073720(int a, int b, int c, int d, int e);
extern char D_002509C8[];
extern char D_0026B338[];

int func_180360(int param_1, int param_2)
{
    int ret;
    int obj;

    ret = func_180420(1.0f);
    obj = func_180610(ret);
    if (obj != 0) {
        *(int *)(obj + 0x44) = param_2;
        func_088720(param_2, obj + 0x48, 0, 0);
        *(void **)(obj + 0x40) = D_002509C8;
        func_073720(obj + 4, (int)D_002509C8, param_1, obj + 0x48,
                      (int)D_0026B338);
        *(int *)(obj + 0x68) = 3;
        *(float *)(obj + 0x60) = 12.0f;
    }
    return ret;
}
