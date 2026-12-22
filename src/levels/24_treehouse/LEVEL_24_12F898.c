/* RAC5 role
 * Symbol: func_12F898
 * Name: UpdateObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Dispatches an object update to the handler of its state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x12F898; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x12F898 */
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

extern void func_131F60(RingActor *object, RingOwner *state);
extern void func_132028(char *object, char *state);
extern void func_1323C8(char *object, char *state);
extern void func_1327D0(char *object, char *state);
extern void func_12F128(char *object, char *state);
extern void func_131B40(char *object);

void func_12F898(char *object, char *state)
{
    switch ((unsigned char)object[0x45]) {
    case 14:
        func_131F60((RingActor *)object, (RingOwner *)state);
        break;
    case 15:
        func_132028(object, state);
        break;
    case 12:
        func_1323C8(object, state);
        break;
    case 11:
        func_1327D0(object, state);
        break;
    case 10:
        func_12F128(object, state);
        func_131B40(object);
        break;
    case 13:
        break;
    }
}
