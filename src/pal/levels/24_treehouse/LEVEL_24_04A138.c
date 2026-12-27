/* RAC5 role
 * Symbol: func_04A138
 * Name: SetupRideCamera
 * Kind: inferred
 * Subsystem: Camera / Guided ride
 * Confidence: medium
 * Behavior: Prepares the camera for a guided ride of an object. Calls
 *   func_034EA8 for the object, clears two values, sets four camera values
 *   from the ride settings with a rate of 0.15 and sets or clears four camera
 *   options.
 * Evidence: The settings are the record at 0x54 of the object D_00204BE8 and
 *   the values are at 0x28 to 0x34. The called functions write fields and flag
 *   bits of the camera record. The caller is the per-frame update of the ride,
 *   which passes the player. Which camera value each field sets is not stated
 *   here.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x04A240
 */

/* LEVEL_24.REL:0x04A240 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0x28];
    float f28;
    float f2C;
    float f30;
    float f34;
} S050FF8;

typedef struct {
    char pad0[0x54];
    S050FF8 *p54;
} G050FF8;

extern G050FF8 *D_00204BE8;
extern void func_034EA8(void *obj);
extern void func_0031D8(float a, float b);
extern void func_0034F0(int a, int b, float x, float y);
extern void func_003520(int a, int b, float x, float y);
extern void func_003550(int a, float x, float y, int b);
extern void func_003690(void *a, void *b, float x, float y);
extern void func_003950(float a);
extern void func_0039A8(int a);
extern void func_0031B0(int a);
extern void func_0031F0(int a, int b, int c);

void func_04A138(void *object)
{
    S050FF8 *s = D_00204BE8->p54;
    func_034EA8(object);
    func_0031D8(0.0f, 0.0f);
    func_0034F0(10, 0, s->f2C, (0.15f * STEP));
    func_003520(10, 0, s->f30, (0.15f * STEP));
    func_003550(10, s->f28, (0.15f * STEP), 0);
    func_003690((void *)10, 0, s->f34, (0.15f * STEP));
    func_003950(0.0f);
    func_0039A8(0);
    func_0031B0(0);
    func_0031F0(0, 1, 1);
}
