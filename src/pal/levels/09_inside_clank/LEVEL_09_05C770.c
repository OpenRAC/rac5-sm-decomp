/* RAC5 role
 * Symbol: func_05C770
 * Name: EnterFlightMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: When the flight check succeeds, selects mode five and starts the matching
 *   animation. Sets both durations to about 133.34 frames.
 * Evidence: ChangeFlightMode receives the old mode and five. The same value five is
 *   saved after both timer writes.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x05C8F0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { char pad0[0x15C]; float f_15C; float f_160; char pad1[0x52]; unsigned char b_1B6; } Timer;
typedef struct { char pad[0x108]; unsigned char b_108; } Obj;
extern Obj D_0021C8C0;
extern Timer D_002206F8;
extern int func_05EE30(void);
extern void func_05E448(void *a0, unsigned char a1, int a2);
extern int func_049F50(void *a0, int a1, int a2, int a3, float f12, float f13);
void func_05C770(void)
{
    Obj *o = &D_0021C8C0;
    if (func_05EE30() != 0) {
        func_05E448(o, o->b_108, 5);
        func_049F50(o, 5, 0, 1, 0.125f, 0.0f);
        D_002206F8.f_160 = (160.0031890869140625f / STEP);
        D_002206F8.f_15C = (160.0031890869140625f / STEP);
        D_002206F8.b_1B6 = 5;
    }
}
