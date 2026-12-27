/* RAC5 role
 * Symbol: func_169A40
 * Name: ActivateElectricExplosion
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Sets the attached record's parameters to 0x800 and about 10.42, sets the
 *   object's own value to about 4.17 and returns success.
 * Evidence: The electricXplo activation callback divides the object value by 30/25. The
 *   two time scales and flag meanings are unverified.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x16AD80
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0x138];
    float f138;
    int w13C;
} Child;

typedef struct {
    char pad0[0x58];
    Child *child;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;

int func_169A40(Obj *o)
{
    Child *c = o->child;

    c->w13C = 0x800;
    c->f138 = 10.416874f;
    o->f70 = (5.0000996589660645f / STEP);
    return 1;
}
