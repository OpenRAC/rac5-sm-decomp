/* RAC5 role
 * Symbol: func_070288
 * Name: ExitAimCamera
 * Kind: descriptive
 * Subsystem: Shared / Third person aiming
 * Confidence: high
 * Behavior: Clear the aim timers and restore the normal camera immediately or blend back
 *   from the saved matrix at a rate of about -0.06667. Mark aiming as finished in state
 *   5.
 * Evidence: PLAYER_Damage can interrupt aiming here. Both paths select D_00003028 but
 *   only SetCameraFromMatrix takes the saved pose and blend rate.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x070410
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_06F0C8(char *rec, int a);
extern void func_040368(char *rec, char *p);
extern void func_040F08(char *rec);
extern void func_0038E8(char *p, int a, int b, float f);
extern void func_0039A0(int a, float f, int b);
extern void func_0039C8(int a, float f, int b);
extern void func_0039F8(int a, float f, int b);
extern void func_003A20(int a, float f, int b);
extern void func_001088(int a, char *p, int b);
extern void func_001760(int a, char *p, int b, char *c, char *d, float f);
extern void func_03F110(char *rec, int a);
extern char D_00003028[];

void func_070288(char *o, int flag)
{
    float one;

    *(int *)(o + 0xF50) = 0;
    *(int *)(o + 0xF9C) = 0;
    *(int *)(o + 0xEF8) = 0;
    func_06F0C8(o, 1);
    if (*(int *)(o + 0xE7C) != 1) {
        if (!(((unsigned char)(*(unsigned long long *)(o + 0xF10) >> 6)) & 1)) {
            func_040368(o, o + 0x60);
        }
    }
    one = 1.0f;
    func_040F08(o);
    func_0038E8(o + 0xDF8, 1000, 3, one);
    func_0039A0(0, one, 2);
    func_0039C8(0, one, 2);
    func_0039F8(0, one, 2);
    func_003A20(0, one, 2);
    if (flag) {
        func_001088(0, D_00003028, 0);
    } else {
        func_001760(0, D_00003028, 0, o + 0xDD8, o + 0xE80, -(0.0555555559694767f * STEP));
    }
    *(int *)(o + 0xE7C) = 5;
    func_03F110(o, ((unsigned char)(*(unsigned long long *)(o + 0x968) >> 8)) & 1);
}
