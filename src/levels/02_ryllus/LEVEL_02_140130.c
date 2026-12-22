/* RAC5 role
 * Symbol: func_140130
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x140130; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x140130 */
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

extern void func_1427F8(RingActor *object, RingOwner *state);
extern void func_1428C0(char *object, char *state);
extern void func_142C60(char *object, char *state);
extern void func_143068(char *object, char *state);
extern void func_13F9C0(char *object, char *state);
extern void func_1423D8(char *object);

void func_140130(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_1427F8((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_1428C0(object, state);
        break;
    case 12:
        func_142C60(object, state);
        break;
    case 11:
        func_143068(object, state);
        break;
    case 10:
        func_13F9C0(object, state);
        func_1423D8(object);
        break;
    case 13:
        break;
    }
}
