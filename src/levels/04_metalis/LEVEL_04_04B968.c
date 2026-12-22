/* RAC5 role
 * Symbol: func_04B968
 * Name: UpdateHeroGroundMotion
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Runs the collision steps of a movement state of the hero in
 *   order: the push away from a contact unless the word at 0x100 is 1, the
 *   ground step, the test for the reach of the held gadget and the update of
 *   the object axes.
 * Evidence: func_04AC40 moves the object away from a contact, func_04AEE8
 *   moves it along its axis with the step, radius and lift given here,
 *   func_04B1B0 casts the reach of the gadget, and func_04A988 rebuilds the
 *   axes from the flat direction. func_04B1A0 is an empty function. The state
 *   that uses this function is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x04B968; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x04B968 */
typedef struct {
    unsigned char pad0[0x100];
    short mode_100;
} Obj;

extern void func_04AC40(Obj *object, float a, float b);
extern void func_04B1A0(Obj *object, float a, float b, float c);
extern void func_04AEE8(Obj *object, float c, float d, float e, int a, int b);
extern void func_04B1B0(Obj *object, float a, float b);
extern void func_04A988(Obj *object);

void func_04B968(Obj *a0)
{
    if (a0->mode_100 != 1)
        func_04AC40(a0, 0.75f, 0.9f);
    func_04B1A0(a0, 0.75f, 0.4f, 0.2f);
    func_04AEE8(a0, 0.75f, 0.4f, 0.2f, 0x68, 0);
    func_04B1B0(a0, 0.75f, 0.5f);
    func_04A988(a0);
}
