/* RAC5 role
 * Symbol: func_06BF40
 * Name: UpdateTeleportBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Builds beam segments, holds the beam and fades it out in 1/25 second steps.
 *   A negative hold duration keeps it active.
 * Evidence: UpdateSurvivalBotTeleport uses this routine. All three active states call
 *   UpdateBeamGeometry and the build loop catches up overdue segments.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x06C060
 */
typedef struct Anim {
    char pad0[0x44];
    float f44;
    char pad48;
    unsigned char s49;
    unsigned char s4A;
} Anim;

typedef struct Def {
    char pad0[0x1C];
    unsigned f1C;
    char pad20[0xC];
    float f2C;
    float f30;
    float f34;
} Def;

extern void func_06D238(Anim *a, Def *d);
extern void func_06C2D8(Anim *a, Def *d);

void func_06BF40(Anim *a, Def *d)
{
    float step;

    if (a->s49 == 1) {
        func_06D238(a, d);
        a->f44 = a->f44 - (1.0f / 25.0f);
        if (a->f44 <= 0.0f) {
            step = d->f2C / (float)d->f1C;
            while (a->f44 <= 0.0f && a->s4A != d->f1C) {
                func_06C2D8(a, d);
                a->f44 = a->f44 + step;
            }
            if (a->s4A == d->f1C) {
                a->f44 = 0.0f;
                a->s49 = 2;
            }
        }
    } else if (a->s49 == 2) {
        func_06D238(a, d);
        a->f44 = a->f44 + (1.0f / 25.0f);
        if (0.0f <= d->f30 && d->f30 <= a->f44) {
            a->f44 = d->f34;
            a->s49 = 3;
        }
    } else if (a->s49 == 3) {
        a->f44 = a->f44 - (1.0f / 25.0f);
        func_06D238(a, d);
        if (a->f44 / d->f34 <= 0.0f) {
            a->f44 = 0.0f;
            a->s49 = 0;
        }
    }
}
