/* RAC5 role
 * Symbol: func_1435C0
 * Name: CreateChainBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Requests a priority slot and returns its handle. On success links the beam
 *   to the target, initializes the endpoints and sets mode three with life 12.
 * Evidence: func_168860 uses this for a chain strike. func_073A28 supplies the target
 *   point for func_05E2B0.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1448A0
 */
extern int func_143680(float value);
extern int func_143870(int handle);
extern void func_073A28(int a, int b, int c, int d);
extern void func_05E2B0(int a, int b, int c, int d, int e);
extern char D_001B0F30[];
extern char D_001C62F8[];

int func_1435C0(int param_1, int param_2)
{
    int ret;
    int obj;

    ret = func_143680(1.0f);
    obj = func_143870(ret);
    if (obj != 0) {
        *(int *)(obj + 0x44) = param_2;
        func_073A28(param_2, obj + 0x48, 0, 0);
        *(void **)(obj + 0x40) = D_001B0F30;
        func_05E2B0(obj + 4, (int)D_001B0F30, param_1, obj + 0x48,
                      (int)D_001C62F8);
        *(int *)(obj + 0x68) = 3;
        *(float *)(obj + 0x60) = 12.0f;
    }
    return ret;
}
