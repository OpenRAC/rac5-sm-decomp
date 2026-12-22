/* RAC5 role
 * Symbol: func_14B260
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x14B260; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x14B260 */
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

extern void func_14D928(RingActor *object, RingOwner *state);
extern void func_14D9F0(char *object, char *state);
extern void func_14DD90(char *object, char *state);
extern void func_14E198(char *object, char *state);
extern void func_14AAF0(char *object, char *state);
extern void func_14D508(char *object);

void func_14B260(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_14D928((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_14D9F0(object, state);
        break;
    case 12:
        func_14DD90(object, state);
        break;
    case 11:
        func_14E198(object, state);
        break;
    case 10:
        func_14AAF0(object, state);
        func_14D508(object);
        break;
    case 13:
        break;
    }
}
