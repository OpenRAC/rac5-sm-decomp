/* RAC5 role
 * Symbol: func_1E3B80
 * Name: StartStateAnimation
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Starts the animation of the new state and records the state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1E3B80; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1E3B80 */
typedef struct {
    unsigned char unknown_00[0x45];
    unsigned char state;
    unsigned char cycle;
} Actor;

extern int func_084DB0(char *actor);
extern void func_084C98(Actor *actor, unsigned int index, float blend, int restart, int enable, float offset);

void func_1E3B80(Actor *actor, unsigned char old_state, unsigned char state)
{
    if (old_state == state)
        return;

    switch (state) {
    case 0:
        func_084C98(actor, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 1:
        func_084C98(actor, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 2:
        if (func_084DB0((char *)actor) != 1)
            func_084C98(actor, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 3:
        actor->cycle = 0;
        func_084C98(actor, 3, 0.15f, 0, 1, 0.0f);
        break;
    case 5:
        actor->cycle = 0;
        func_084C98(actor, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        actor->cycle = 0;
        func_084C98(actor, 4, 0.15f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}
