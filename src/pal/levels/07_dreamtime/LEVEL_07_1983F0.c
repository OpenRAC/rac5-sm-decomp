/* RAC5 role
 * Symbol: func_1983F0
 * Name: StartCloverSwing
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl07Clover
 * Confidence: medium
 * Behavior: Starts the clover swing with a step of -0.036, builds a sideways direction
 *   and enters state one.
 * Evidence: func_198210 normalizes a horizontal displacement and crosses it with
 *   D_0022CB88. UpdateDreamClover uses this axis for the swing.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x199850
 */
typedef struct { float f00,f04,f08,f0C,f10,f14,f18; } Obj;
typedef struct { char pad0[0x45]; unsigned char b45; char pad1[0x12]; void *p58; } S;
void func_198210(S *s);
void func_1983F0(S *s)
{
    Obj *o = s->p58;
    o->f18 = -0.036f;
    func_198210(s);
    s->b45 = 1;
}
