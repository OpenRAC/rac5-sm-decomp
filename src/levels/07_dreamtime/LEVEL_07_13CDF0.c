/* RAC5 role
 * Symbol: func_13CDF0
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x13CDF0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x13CDF0 */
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

extern void func_13F4B8(RingActor *object, RingOwner *state);
extern void func_13F580(char *object, char *state);
extern void func_13F920(char *object, char *state);
extern void func_13FD28(char *object, char *state);
extern void func_13C680(char *object, char *state);
extern void func_13F098(char *object);

void func_13CDF0(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_13F4B8((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_13F580(object, state);
        break;
    case 12:
        func_13F920(object, state);
        break;
    case 11:
        func_13FD28(object, state);
        break;
    case 10:
        func_13C680(object, state);
        func_13F098(object);
        break;
    case 13:
        break;
    }
}
