/* RAC5 role
 * Symbol: func_1ABD18
 * Name: ActivateShockRocketShot
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Starts the shot with a timer of 50 and a factor of 0.96. Clears its mode,
 *   three counters and two other state fields, then returns success.
 * Evidence: The ShockRocketShot activation callback clears the three adjacent counters
 *   in a loop. The use of the 0.96 factor is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1AD1C8
 */
typedef struct {
    int w0;
    int w4;
    int arr[3];
    char pad14[0x24 - 0x14];
    float f24;
    char pad28[0x34 - 0x28];
    int w34;
} State;

typedef struct {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0x58 - 0x46];
    State *state;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;

int func_1ABD18(Obj *o)
{
    State *s;
    unsigned int i;

    s = o->state;
    o->f70 = 50.0f;
    o->b45 = 0;
    for (i = 0; i < 3; i++)
        s->arr[i] = 0;
    s->w34 = 0;
    s->w4 = 0;
    s->f24 = 0.96f;
    return 1;
}
