/* RAC5 role
 * Symbol: func_043328
 * Name: UpdateHeroGroundMotion
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Runs the collision steps of a movement state of the hero in
 *   order: the push away from a contact unless the word at 0x100 is 1, the
 *   ground step, the test for the reach of the held gadget and the update of
 *   the object axes.
 * Evidence: func_042600 moves the object away from a contact, func_0428A8
 *   moves it along its axis with the step, radius and lift given here,
 *   func_042B70 casts the reach of the gadget, and func_042348 rebuilds the
 *   axes from the flat direction. func_042B60 is an empty function. The state
 *   that uses this function is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x043328; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x043328 */
typedef struct {
    unsigned char pad0[0x100];
    short mode_100;
} Obj;

extern void func_042600(Obj *object, float a, float b);
extern void func_042B60(Obj *object, float a, float b, float c);
extern void func_0428A8(Obj *object, float c, float d, float e, int a, int b);
extern void func_042B70(Obj *object, float a, float b);
extern void func_042348(Obj *object);

void func_043328(Obj *a0)
{
    if (a0->mode_100 != 1)
        func_042600(a0, 0.75f, 0.9f);
    func_042B60(a0, 0.75f, 0.4f, 0.2f);
    func_0428A8(a0, 0.75f, 0.4f, 0.2f, 0x68, 0);
    func_042B70(a0, 0.75f, 0.5f);
    func_042348(a0);
}
