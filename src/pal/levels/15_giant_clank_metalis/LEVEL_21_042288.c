/* RAC5 role
 * Symbol: func_042288
 * Name: SetupRideCamera
 * Kind: inferred
 * Subsystem: Camera / Guided ride
 * Confidence: medium
 * Behavior: Prepares the camera for a guided ride of an object. Calls
 *   func_02F6D8 for the object, clears two values, sets four camera values
 *   from the ride settings with a rate of 0.15 and sets or clears four camera
 *   options.
 * Evidence: The settings are the record at 0x54 of the object D_00180E18 and
 *   the values are at 0x28 to 0x34. The called functions write fields and flag
 *   bits of the camera record. The caller is the per-frame update of the ride,
 *   which passes the player. Which camera value each field sets is not stated
 *   here.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x042360
 */

/* LEVEL_21.REL:0x042360 */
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

extern G050FF8 *D_00180E18;
extern void func_02F6D8(void *obj);
extern void func_002F28(float a, float b);
extern void func_003240(int a, int b, float x, float y);
extern void func_003270(int a, int b, float x, float y);
extern void func_0032A0(int a, float x, float y, int b);
extern void func_0033E0(void *a, void *b, float x, float y);
extern void func_0036A0(float a);
extern void func_0036F8(int a);
extern void func_002F00(int a);
extern void func_002F40(int a, int b, int c);

void func_042288(void *object)
{
    S050FF8 *s = D_00180E18->p54;
    func_02F6D8(object);
    func_002F28(0.0f, 0.0f);
    func_003240(10, 0, s->f2C, (0.15f * STEP));
    func_003270(10, 0, s->f30, (0.15f * STEP));
    func_0032A0(10, s->f28, (0.15f * STEP), 0);
    func_0033E0((void *)10, 0, s->f34, (0.15f * STEP));
    func_0036A0(0.0f);
    func_0036F8(0);
    func_002F00(0);
    func_002F40(0, 1, 1);
}
