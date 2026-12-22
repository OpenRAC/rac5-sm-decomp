/* RAC5 role
 * Symbol: func_04A518
 * Name: UpdateHeroGroundMotion
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Runs the collision steps of a movement state of the hero in
 *   order: the push away from a contact unless the word at 0x100 is 1, the
 *   ground step, the test for the reach of the held gadget and the update of
 *   the object axes.
 * Evidence: func_0497F0 moves the object away from a contact, func_049A98
 *   moves it along its axis with the step, radius and lift given here,
 *   func_049D60 casts the reach of the gadget, and func_049538 rebuilds the
 *   axes from the flat direction. func_049D50 is an empty function. The state
 *   that uses this function is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x04A518; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x04A518 */
typedef struct {
    unsigned char pad0[0x100];
    short mode_100;
} Obj;

extern void func_0497F0(Obj *object, float a, float b);
extern void func_049D50(Obj *object, float a, float b, float c);
extern void func_049A98(Obj *object, float c, float d, float e, int a, int b);
extern void func_049D60(Obj *object, float a, float b);
extern void func_049538(Obj *object);

void func_04A518(Obj *a0)
{
    if (a0->mode_100 != 1)
        func_0497F0(a0, 0.75f, 0.9f);
    func_049D50(a0, 0.75f, 0.4f, 0.2f);
    func_049A98(a0, 0.75f, 0.4f, 0.2f, 0x68, 0);
    func_049D60(a0, 0.75f, 0.5f);
    func_049538(a0);
}
