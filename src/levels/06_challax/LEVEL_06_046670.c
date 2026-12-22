/* RAC5 role
 * Symbol: func_046670
 * Name: UpdateHeroGroundMotion
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Runs the collision steps of a movement state of the hero in
 *   order: the push away from a contact unless the word at 0x100 is 1, the
 *   ground step, the test for the reach of the held gadget and the update of
 *   the object axes.
 * Evidence: func_045948 moves the object away from a contact, func_045BF0
 *   moves it along its axis with the step, radius and lift given here,
 *   func_045EB8 casts the reach of the gadget, and func_045690 rebuilds the
 *   axes from the flat direction. func_045EA8 is an empty function. The state
 *   that uses this function is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x046670; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x046670 */
typedef struct {
    unsigned char pad0[0x100];
    short mode_100;
} Obj;

extern void func_045948(Obj *object, float a, float b);
extern void func_045EA8(Obj *object, float a, float b, float c);
extern void func_045BF0(Obj *object, float c, float d, float e, int a, int b);
extern void func_045EB8(Obj *object, float a, float b);
extern void func_045690(Obj *object);

void func_046670(Obj *a0)
{
    if (a0->mode_100 != 1)
        func_045948(a0, 0.75f, 0.9f);
    func_045EA8(a0, 0.75f, 0.4f, 0.2f);
    func_045BF0(a0, 0.75f, 0.4f, 0.2f, 0x68, 0);
    func_045EB8(a0, 0.75f, 0.5f);
    func_045690(a0);
}
