/* RAC5 role
 * Symbol: func_171628
 * Name: InitVehiclePickupCycle
 * Kind: inferred
 * Subsystem: Metalis / Vehicles
 * Confidence: medium
 * Behavior: Clears both pickup links, sets the mode flag and starts a 125-frame delay.
 *   Returns one.
 * Evidence: The paired vehicle update uses the two slots before and after release. Its
 *   restart delay is also 125.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x172950
 */
typedef struct {
    char pad_00[0x60];
    int w60;
    int w64;
} Sub;

typedef struct {
    char pad00[0x47];
    unsigned char b47;
    char pad48[0x10];
    Sub *sub;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;

int func_171628(Obj *o)
{
    Sub *s;

    s = o->sub;
    s->w60 = 0;
    s->w64 = 0;
    o->f70 = 125.0f;
    o->b47 = 1;
    return 1;
}
