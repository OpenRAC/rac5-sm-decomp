/* RAC5 role
 * Symbol: func_15AFA8
 * Name: InitMeteorTimers
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Converts three controller intervals to frames at 25 frames per second and
 *   loads the third into the initial countdown. Returns -1.
 * Evidence: The class table assigns this activation to MeteorController.
 *   UpdateMeteorController decrements the timer at 0x70 before spawning a meteor.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x15C2C0
 */
typedef struct {
    char pad00[0xC];
    float fC;
    float f10;
    float f14;
} Rec;

typedef struct {
    char pad00[0x54];
    Rec *rec;
    char pad58[0x70 - 0x58];
    float f70;
} Obj;

int func_15AFA8(Obj *o)
{
    Rec *r;

    r = o->rec;
    r->f10 = r->f10 * 25.0f;
    r->fC = r->fC * 25.0f;
    r->f14 = r->f14 * 25.0f;
    o->f70 = r->f14;
    return -1;
}
