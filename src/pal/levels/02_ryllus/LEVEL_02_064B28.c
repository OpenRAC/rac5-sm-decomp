/* RAC5 role
 * Symbol: func_064B28
 * Name: EnterFlightMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: When the flight check succeeds, selects mode five and starts the matching
 *   animation. Sets both durations to about 133.34 frames.
 * Evidence: ChangeFlightMode receives the old mode and five. The same value five is
 *   saved after both timer writes.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x064CA8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { char pad0[0x15C]; float f_15C; float f_160; char pad1[0x52]; unsigned char b_1B6; } Timer;
typedef struct { char pad[0x108]; unsigned char b_108; } Obj;
extern Obj D_0024C650;
extern Timer D_00250488;
extern int func_0671E8(void);
extern void func_066800(void *a0, unsigned char a1, int a2);
extern int func_052998(void *a0, int a1, int a2, int a3, float f12, float f13);
void func_064B28(void)
{
    Obj *o = &D_0024C650;
    if (func_0671E8() != 0) {
        func_066800(o, o->b_108, 5);
        func_052998(o, 5, 0, 1, 0.125f, 0.0f);
        D_00250488.f_160 = (160.0031890869140625f / STEP);
        D_00250488.f_15C = (160.0031890869140625f / STEP);
        D_00250488.b_1B6 = 5;
    }
}
