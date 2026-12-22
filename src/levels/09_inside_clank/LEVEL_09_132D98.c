/* RAC5 role
 * Symbol: func_132D98
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x132D98; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x132D98 */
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

extern void func_135460(RingActor *object, RingOwner *state);
extern void func_135528(char *object, char *state);
extern void func_1358C8(char *object, char *state);
extern void func_135CD0(char *object, char *state);
extern void func_132628(char *object, char *state);
extern void func_135040(char *object);

void func_132D98(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_135460((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_135528(object, state);
        break;
    case 12:
        func_1358C8(object, state);
        break;
    case 11:
        func_135CD0(object, state);
        break;
    case 10:
        func_132628(object, state);
        func_135040(object);
        break;
    case 13:
        break;
    }
}
