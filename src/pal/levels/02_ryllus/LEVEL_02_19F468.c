/* RAC5 role
 * Symbol: func_19F468
 * Name: AdvanceBeamContact
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Advances the beam fade and credits the owner when the old timer exceeds
 *   16.66675. Can reverse the fade when the target leaves.
 * Evidence: IsTargetInsideBeam guards the reversal. Losing contact clears the target
 *   and replaces elapsed time with the remaining interval.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1A08E8
 */
typedef struct {
    int w0;
    int w4;
    char pad8[0x14];
    unsigned char b1C;
} Owner;
typedef struct {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0x0E];
    Owner *p54;
    char pad58[0x18];
    float f70;
} Obj;
typedef struct {
    char pad0[0x70];
    float f70;
} Inner;
extern void func_19F808(Obj *o, int a);
extern void func_19F998(Obj *o);
extern int func_19F610(Obj *o, int a);

void func_19F468(Obj *o)
{
    Owner *s = o->p54;
    if (o->f70++ > 16.66675f) {
        *(int *)&o->f70 = 0;
        o->b45 = 3;
        ((Inner *)s->w0)->f70 += 1.0f;
    }
    func_19F808(o, 1);
    func_19F998(o);
    if (s->b1C == 0) {
        if (func_19F610(o, s->w4) == 0) {
            o->b45 = 2;
            o->f70 = 16.66675f - o->f70;
            s->w4 = 0;
        }
    }
}
