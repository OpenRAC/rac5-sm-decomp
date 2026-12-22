/* RAC5 role
 * Symbol: func_139DB8
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x139DB8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x139DB8 */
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

extern void func_13C480(RingActor *object, RingOwner *state);
extern void func_13C548(char *object, char *state);
extern void func_13C8E8(char *object, char *state);
extern void func_13CCF0(char *object, char *state);
extern void func_139648(char *object, char *state);
extern void func_13C060(char *object);

void func_139DB8(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_13C480((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_13C548(object, state);
        break;
    case 12:
        func_13C8E8(object, state);
        break;
    case 11:
        func_13CCF0(object, state);
        break;
    case 10:
        func_139648(object, state);
        func_13C060(object);
        break;
    case 13:
        break;
    }
}
