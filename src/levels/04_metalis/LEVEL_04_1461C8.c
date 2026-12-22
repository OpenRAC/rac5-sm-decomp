/* RAC5 role
 * Symbol: func_1461C8
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1461C8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1461C8 */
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

extern void func_148890(RingActor *object, RingOwner *state);
extern void func_148958(char *object, char *state);
extern void func_148CF8(char *object, char *state);
extern void func_149100(char *object, char *state);
extern void func_145A58(char *object, char *state);
extern void func_148470(char *object);

void func_1461C8(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_148890((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_148958(object, state);
        break;
    case 12:
        func_148CF8(object, state);
        break;
    case 11:
        func_149100(object, state);
        break;
    case 10:
        func_145A58(object, state);
        func_148470(object);
        break;
    case 13:
        break;
    }
}
