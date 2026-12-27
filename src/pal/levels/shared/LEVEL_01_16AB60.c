/* RAC5 role
 * Symbol: func_16AB60
 * Name: ActivateElectroBall
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Clears the two effect slots and starts their ramps at zero and three. Sets
 *   unit scale, marks one field invalid with -1 and returns success.
 * Evidence: The ElectroBall activation callback increases the starting value by three
 *   between slots. The use of the field set to -1 is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x16BEA0
 */
typedef struct Rec {
    int w00;
    int slot[2];
    float ramp[2];
    int w14;
    float scale;
    int w1C;
    int w20;
    int w24;
} Rec;

typedef struct Obj {
    char pad0[0x58];
    Rec *rec;
} Obj;

int func_16AB60(Obj *o)
{
    Rec *r;
    unsigned int i;
    float x;

    r = o->rec;
    x = 0.0f;
    r->w00 = 0;
    for (i = 0; i < 2; i++) {
        r->slot[i] = 0;
        r->ramp[i] = x;
        x += 3.0f;
    }
    r->w20 = -1;
    r->scale = 1.0f;
    r->w14 = 0;
    r->w1C = 0;
    r->w24 = 0;
    return 1;
}
