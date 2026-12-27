/* RAC5 role
 * Symbol: func_05C930
 * Name: EnterFlightMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: When the flight check succeeds, selects mode five and starts the matching
 *   animation. Sets both durations to about 133.34 frames.
 * Evidence: ChangeFlightMode receives the old mode and five. The same value five is
 *   saved after both timer writes.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x05CAB0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { char pad0[0x15C]; float f_15C; float f_160; char pad1[0x52]; unsigned char b_1B6; } Timer;
typedef struct { char pad[0x108]; unsigned char b_108; } Obj;
extern Obj D_00221EC0;
extern Timer D_00225CF8;
extern int func_05EFF0(void);
extern void func_05E608(void *a0, unsigned char a1, int a2);
extern int func_04A168(void *a0, int a1, int a2, int a3, float f12, float f13);
void func_05C930(void)
{
    Obj *o = &D_00221EC0;
    if (func_05EFF0() != 0) {
        func_05E608(o, o->b_108, 5);
        func_04A168(o, 5, 0, 1, 0.125f, 0.0f);
        D_00225CF8.f_160 = (160.0031890869140625f / STEP);
        D_00225CF8.f_15C = (160.0031890869140625f / STEP);
        D_00225CF8.b_1B6 = 5;
    }
}
