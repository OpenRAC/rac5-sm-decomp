/* RAC5 role
 * Symbol: func_1381C8
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1381C8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1381C8 */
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

extern void func_13A890(RingActor *object, RingOwner *state);
extern void func_13A958(char *object, char *state);
extern void func_13ACF8(char *object, char *state);
extern void func_13B100(char *object, char *state);
extern void func_137A58(char *object, char *state);
extern void func_13A470(char *object);

void func_1381C8(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_13A890((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_13A958(object, state);
        break;
    case 12:
        func_13ACF8(object, state);
        break;
    case 11:
        func_13B100(object, state);
        break;
    case 10:
        func_137A58(object, state);
        func_13A470(object);
        break;
    case 13:
        break;
    }
}
