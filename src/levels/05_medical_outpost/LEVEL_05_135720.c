/* RAC5 role
 * Symbol: func_135720
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x135720; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x135720 */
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

extern void func_137DE8(RingActor *object, RingOwner *state);
extern void func_137EB0(char *object, char *state);
extern void func_138250(char *object, char *state);
extern void func_138658(char *object, char *state);
extern void func_134FB0(char *object, char *state);
extern void func_1379C8(char *object);

void func_135720(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_137DE8((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_137EB0(object, state);
        break;
    case 12:
        func_138250(object, state);
        break;
    case 11:
        func_138658(object, state);
        break;
    case 10:
        func_134FB0(object, state);
        func_1379C8(object);
        break;
    case 13:
        break;
    }
}
