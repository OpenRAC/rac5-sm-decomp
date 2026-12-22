/* RAC5 role
 * Symbol: func_137C40
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x137C40; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x137C40 */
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

extern void func_13A308(RingActor *object, RingOwner *state);
extern void func_13A3D0(char *object, char *state);
extern void func_13A770(char *object, char *state);
extern void func_13AB78(char *object, char *state);
extern void func_1374D0(char *object, char *state);
extern void func_139EE8(char *object);

void func_137C40(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_13A308((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_13A3D0(object, state);
        break;
    case 12:
        func_13A770(object, state);
        break;
    case 11:
        func_13AB78(object, state);
        break;
    case 10:
        func_1374D0(object, state);
        func_139EE8(object);
        break;
    case 13:
        break;
    }
}
