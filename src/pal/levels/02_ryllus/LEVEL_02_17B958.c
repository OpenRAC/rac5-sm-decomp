/* RAC5 role
 * Symbol: func_17B958
 * Name: InitTimedObject
 * Kind: descriptive
 * Subsystem: Level data / Record setup
 * Confidence: medium
 * Behavior: Converts the duration to frames at 25 per second, clears a field and
 *   resolves a nonzero level offset. Selects state two if the lookup succeeds.
 * Evidence: The pointer adds the level base. The meaning of the lookup pair 0x19 and
 *   0xFF is uncertain.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x17CCD8
 */
typedef struct Rec { char pad00[0x10]; float f10; int w14; int w18; } Rec;
typedef struct Obj { char pad00[0x45]; unsigned char b45; unsigned char b46; char pad47[0x0D]; Rec *f54; char pad58[0x1E]; unsigned char b76; } Obj;
extern int D_0021BD54;
extern int func_027BF0(int offset, unsigned char mask);
int func_17B958(Obj *o)
{
    Rec *r = o->f54;
    r->f10 = r->f10 * 25.0f;
    o->b46 = 4;
    o->b76 = 0x18;
    r->w18 = 0;
    if (r->w14 != 0) { r->w14 = D_0021BD54 + r->w14; }
    if (func_027BF0(0x19, 0xFF) == 1) { o->b45 = 2; }
    return 1;
}
