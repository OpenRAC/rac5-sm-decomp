/* RAC5 role
 * Symbol: func_164D20
 * Name: SetObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Changes the state of an object and does the entry action of the
 *   new state.
 * Evidence: Its case table has 7 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x164D20; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x164D20 */
typedef struct {
    unsigned char unknown_00[0x64];
    unsigned int flags;
} LinkedObject;

typedef struct {
    LinkedObject *head;
    unsigned char unknown_04[0x108];
    unsigned char mode;
} ActorLinks;

typedef struct {
    unsigned char unknown_00[0x45];
    unsigned char state;
    unsigned char unknown_46[0x12];
    ActorLinks *links;
} Actor;

extern const float D_244298;
extern void func_080188(Actor *actor, unsigned int index, float blend, int restart, int enable, float offset);
extern void func_033E88(char *actor, int mode);
extern void func_1DDCF8(Actor *actor);
extern void func_1DDD78(char *actor);
extern void func_1DDE00(Actor *actor);
extern void func_1DDE60(char *actor);

void func_164D20(Actor *actor, unsigned char old_state, unsigned char state)
{
    ActorLinks *links = actor->links;

    if (old_state == state)
        return;

    switch (state) {
    case 1:
        func_1DDCF8(actor);
        links->head->flags |= 0x1000;
        break;
    case 0:
        links->mode = 0;
        func_080188(actor, 0, D_244298, 0, 1, 0.0f);
        goto select_mode_zero;
    case 2:
        links->mode = 2;
        func_080188(actor, 2, D_244298, 0, 1, 0.0f);
        func_033E88((char *)actor, 1);
        break;
    case 3:
        func_1DDD78((char *)actor);
        break;
    case 4:
    select_mode_zero:
        func_033E88((char *)actor, 0);
        break;
    case 5:
        func_1DDE00(actor);
        break;
    case 6:
        func_1DDE60((char *)actor);
        break;
    }

    actor->state = state;
}
