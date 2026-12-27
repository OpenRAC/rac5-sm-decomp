/* RAC5 role
 * Symbol: func_056310
 * Name: SetupRideCamera
 * Kind: inferred
 * Subsystem: Camera / Guided ride
 * Confidence: medium
 * Behavior: Prepares the camera for a guided ride of an object. Calls
 *   func_040F08 for the object, clears two values, sets four camera values
 *   from the ride settings with a rate of 0.15 and sets or clears four camera
 *   options.
 * Evidence: The settings are the record at 0x54 of the object D_00287F78 and
 *   the values are at 0x28 to 0x34. The called functions write fields and flag
 *   bits of the camera record. The caller is the per-frame update of the ride,
 *   which passes the player. Which camera value each field sets is not stated
 *   here.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x056478
 */

/* LEVEL_08.REL:0x056478 */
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

extern G050FF8 *D_00287F78;
extern void func_040F08(void *obj);
extern void func_003400(float a, float b);
extern void func_003718(int a, int b, float x, float y);
extern void func_003748(int a, int b, float x, float y);
extern void func_003778(int a, float x, float y, int b);
extern void func_0038B8(void *a, void *b, float x, float y);
extern void func_003BB0(float a);
extern void func_003C08(int a);
extern void func_0033D8(int a);
extern void func_003418(int a, int b, int c);

void func_056310(void *object)
{
    S050FF8 *s = D_00287F78->p54;
    func_040F08(object);
    func_003400(0.0f, 0.0f);
    func_003718(10, 0, s->f2C, (0.15f * STEP));
    func_003748(10, 0, s->f30, (0.15f * STEP));
    func_003778(10, s->f28, (0.15f * STEP), 0);
    func_0038B8((void *)10, 0, s->f34, (0.15f * STEP));
    func_003BB0(0.0f);
    func_003C08(0);
    func_0033D8(0);
    func_003418(0, 1, 1);
}
