/* RAC5 role
 * Symbol: func_171090
 * Name: InitVehicleItemCycle
 * Kind: inferred
 * Subsystem: Metalis / Vehicles
 * Confidence: medium
 * Behavior: Clears both item links and starts a 250-frame wait. Returns one.
 * Evidence: The vehicle controller uses the same slots for held and released items and
 *   resets the same delay.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1723B8
 */
typedef struct {
    char pad00[0x60];
    int w60;
    int w64;
} Rec;

typedef struct {
    char pad00[0x58];
    Rec *rec;
    char pad5C[0x14];
    float timer;
} Obj;

int func_171090(Obj *o)
{
    Rec *r = o->rec;

    r->w60 = 0;
    r->w64 = 0;
    o->timer = 250.0f;
    return 1;
}
