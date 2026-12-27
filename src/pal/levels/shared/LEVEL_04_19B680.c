/* RAC5 role
 * Symbol: func_19B680
 * Name: StartTimedState
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: high
 * Behavior: Enters state two with a 250-frame timer and sets the linked counter to 25.
 *   Returns one.
 * Evidence: The main timer is a float and the linked value is an integer. Their later
 *   interaction is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x19CAB8
 */
typedef struct {
    char pad00[0x3C];
    int w3C;
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    Rec *rec;
    char pad5C[0x14];
    float timer;
} Obj;

int func_19B680(Obj *o)
{
    o->state = 2;
    o->timer = 250.0f;
    o->rec->w3C = 25;
    return 1;
}
