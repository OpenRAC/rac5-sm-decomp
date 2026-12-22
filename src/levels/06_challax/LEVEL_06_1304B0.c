/* RAC5 role
 * Symbol: func_1304B0
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1304B0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1304B0 */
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

extern void func_132B78(RingActor *object, RingOwner *state);
extern void func_132C40(char *object, char *state);
extern void func_132FE0(char *object, char *state);
extern void func_1333E8(char *object, char *state);
extern void func_12FD40(char *object, char *state);
extern void func_132758(char *object);

void func_1304B0(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_132B78((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_132C40(object, state);
        break;
    case 12:
        func_132FE0(object, state);
        break;
    case 11:
        func_1333E8(object, state);
        break;
    case 10:
        func_12FD40(object, state);
        func_132758(object);
        break;
    case 13:
        break;
    }
}
