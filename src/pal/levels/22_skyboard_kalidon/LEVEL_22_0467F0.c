/* RAC5 role
 * Symbol: func_0467F0
 * Name: SetupRideCamera
 * Kind: inferred
 * Subsystem: Camera / Guided ride
 * Confidence: medium
 * Behavior: Prepares the camera for a guided ride of an object. Calls
 *   func_0319C0 for the object, clears two values, sets four camera values
 *   from the ride settings with a rate of 0.15 and sets or clears four camera
 *   options.
 * Evidence: The settings are the record at 0x54 of the object D_0018A8E8 and
 *   the values are at 0x28 to 0x34. The called functions write fields and flag
 *   bits of the camera record. The caller is the per-frame update of the ride,
 *   which passes the player. Which camera value each field sets is not stated
 *   here.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0468F8
 */

/* LEVEL_22.REL:0x0468F8 */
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

extern G050FF8 *D_0018A8E8;
extern void func_0319C0(void *obj);
extern void func_003140(float a, float b);
extern void func_003468(int a, int b, float x, float y);
extern void func_003498(int a, int b, float x, float y);
extern void func_0034C8(int a, float x, float y, int b);
extern void func_003608(void *a, void *b, float x, float y);
extern void func_0038C8(float a);
extern void func_003920(int a);
extern void func_003118(int a);
extern void func_003158(int a, int b, int c);

void func_0467F0(void *object)
{
    S050FF8 *s = D_0018A8E8->p54;
    func_0319C0(object);
    func_003140(0.0f, 0.0f);
    func_003468(10, 0, s->f2C, (0.15f * STEP));
    func_003498(10, 0, s->f30, (0.15f * STEP));
    func_0034C8(10, s->f28, (0.15f * STEP), 0);
    func_003608((void *)10, 0, s->f34, (0.15f * STEP));
    func_0038C8(0.0f);
    func_003920(0);
    func_003118(0);
    func_003158(0, 1, 1);
}
