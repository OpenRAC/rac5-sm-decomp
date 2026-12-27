/* RAC5 role
 * Symbol: func_16F310
 * Name: UpdateBouncingFragment
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Launches the fragment, then steps its bounce. At 25 frames switches to
 *   state two and begins fading on the following update.
 * Evidence: Both moving states call StepBouncingFragment. Only the last calls the fade
 *   routine and the timer advances after the switch.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x170680
 */
typedef struct Obj {
    char pad0[0x45];
    unsigned char state;
    char pad46[0x70 - 0x46];
    float timer;
} Obj;

extern void func_16F3B8(Obj *o);
extern void func_16F5F0(Obj *o);
extern void func_16F8A8(Obj *o);

void func_16F310(Obj *o)
{
    if (o->state == 0) {
        func_16F3B8(o);
    } else if (o->state == 1) {
        if (o->timer >= 25.0f) {
            o->timer = 0.0f;
            o->state = 2;
        }
        func_16F5F0(o);
    } else if (o->state == 2) {
        func_16F5F0(o);
        func_16F8A8(o);
    }
    o->timer = o->timer + 1.0f;
}
