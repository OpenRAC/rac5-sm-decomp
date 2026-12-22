/* RAC5 role
 * Symbol: func_03BF30
 * Name: UpdateHeroGroundMotion
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Runs the collision steps of a movement state of the hero in
 *   order: the push away from a contact unless the word at 0x100 is 1, the
 *   ground step, the test for the reach of the held gadget and the update of
 *   the object axes.
 * Evidence: func_03B208 moves the object away from a contact, func_03B4B0
 *   moves it along its axis with the step, radius and lift given here,
 *   func_03B778 casts the reach of the gadget, and func_03AF50 rebuilds the
 *   axes from the flat direction. func_03B768 is an empty function. The state
 *   that uses this function is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x03BF30; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x03BF30 */
typedef struct {
    unsigned char pad0[0x100];
    short mode_100;
} Obj;

extern void func_03B208(Obj *object, float a, float b);
extern void func_03B768(Obj *object, float a, float b, float c);
extern void func_03B4B0(Obj *object, float c, float d, float e, int a, int b);
extern void func_03B778(Obj *object, float a, float b);
extern void func_03AF50(Obj *object);

void func_03BF30(Obj *a0)
{
    if (a0->mode_100 != 1)
        func_03B208(a0, 0.75f, 0.9f);
    func_03B768(a0, 0.75f, 0.4f, 0.2f);
    func_03B4B0(a0, 0.75f, 0.4f, 0.2f, 0x68, 0);
    func_03B778(a0, 0.75f, 0.5f);
    func_03AF50(a0);
}
