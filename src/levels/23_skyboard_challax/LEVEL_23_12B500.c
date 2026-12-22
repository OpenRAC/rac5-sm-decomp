/* RAC5 role
 * Symbol: func_12B500
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x12B500; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x12B500 */
typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x46 - 0x3C];
    unsigned char count;
} RingActor;

typedef struct {
    char pad00[0x38];
    void *w38;
    char pad3C[0xEF - 0x3C];
    unsigned char bEF;
} RingOwner;

extern void func_12DBC8(RingActor *object, RingOwner *state);
extern void func_12DC90(char *object, char *state);
extern void func_12E030(char *object, char *state);
extern void func_12E438(char *object, char *state);
extern void func_12AD90(char *object, char *state);
extern void func_12D7A8(char *object);

void func_12B500(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_12DBC8((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_12DC90(object, state);
        break;
    case 12:
        func_12E030(object, state);
        break;
    case 11:
        func_12E438(object, state);
        break;
    case 10:
        func_12AD90(object, state);
        func_12D7A8(object);
        break;
    case 13:
        break;
    }
}
