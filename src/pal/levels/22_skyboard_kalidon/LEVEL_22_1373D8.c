/* RAC5 role
 * Symbol: func_1373D8
 * Name: SwitchRiderSound
 * Kind: inferred
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Stops the previous voice and attaches the new sound if present. Blocks
 *   further changes for 25 frames and ignores repeated selections.
 * Evidence: Rider_UpdateMovement calls this routine. The start and stop calls match
 *   those used by the oscillating parts.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x138668
 */
typedef struct Val { char pad00[0x14]; float f14, f18, f1C, f20; } Val;
typedef struct Dat { char pad00[0xBC]; void *wBC; Val *wC0; char padC4[0xC]; float fD0; } Dat;
typedef struct Obj { char pad00[0x58]; Dat *f58; } Obj;
extern void func_073510(void *p);
extern void func_0733A8(Obj *o, Val *v, void **slot, int a, int b, int c, int d, int e, float f14, float f18, float f1C, float f20);
static __inline__ void Attach(Obj *o, Val *v, void **slot)
{
    if (v != 0)
        func_0733A8(o, v, slot, 0, 0, 0, 0, 1, v->f14, v->f18, v->f1C, v->f20);
}
void func_1373D8(Obj *o, Val *value)
{
    Dat *d;
    if (o == 0) return;
    d = o->f58;
    if (d->fD0 > 0.0f) return;
    if (d->wC0 == value) return;
    if (d->wBC != 0) func_073510(d->wBC);
    d->wC0 = value;
    Attach(o, value, &d->wBC);
    d->fD0 = 25.0f;
}
