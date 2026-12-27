/* RAC5 role
 * Symbol: func_04A320
 * Name: SetupRideCamera
 * Kind: inferred
 * Subsystem: Camera / Guided ride
 * Confidence: medium
 * Behavior: Prepares the camera for a guided ride of an object. Calls
 *   func_0352A0 for the object, clears two values, sets four camera values
 *   from the ride settings with a rate of 0.15 and sets or clears four camera
 *   options.
 * Evidence: The settings are the record at 0x54 of the object D_00206168 and
 *   the values are at 0x28 to 0x34. The called functions write fields and flag
 *   bits of the camera record. The caller is the per-frame update of the ride,
 *   which passes the player. Which camera value each field sets is not stated
 *   here.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x04A428
 */

/* LEVEL_23.REL:0x04A428 */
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

extern G050FF8 *D_00206168;
extern void func_0352A0(void *obj);
extern void func_0033D0(float a, float b);
extern void func_0036F8(int a, int b, float x, float y);
extern void func_003728(int a, int b, float x, float y);
extern void func_003758(int a, float x, float y, int b);
extern void func_003898(void *a, void *b, float x, float y);
extern void func_003B58(float a);
extern void func_003BB0(int a);
extern void func_0033A8(int a);
extern void func_0033E8(int a, int b, int c);

void func_04A320(void *object)
{
    S050FF8 *s = D_00206168->p54;
    func_0352A0(object);
    func_0033D0(0.0f, 0.0f);
    func_0036F8(10, 0, s->f2C, (0.15f * STEP));
    func_003728(10, 0, s->f30, (0.15f * STEP));
    func_003758(10, s->f28, (0.15f * STEP), 0);
    func_003898((void *)10, 0, s->f34, (0.15f * STEP));
    func_003B58(0.0f);
    func_003BB0(0);
    func_0033A8(0);
    func_0033E8(0, 1, 1);
}
