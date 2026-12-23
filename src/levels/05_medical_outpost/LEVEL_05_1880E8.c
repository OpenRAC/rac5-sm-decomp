/* RAC5 role
 * Symbol: func_1880E8
 * Name: FinishBossStep
 * Kind: inferred
 * Subsystem: Moby / Medical outpost boss
 * Confidence: medium
 * Behavior: Reacts to the end of a step of the actor. In state 11 it clears
 *   two progress bytes of the saved data and starts an event with id 6. In
 *   state 3 it starts two camera shakes, clears flag 0x10 of the actor,
 *   chooses the next state and switches to it. In every other state it does
 *   nothing. Returns nothing.
 * Evidence: func_186E08 chooses a state from the current one and func_1865E8
 *   switches the actor to it. The accepted LEVEL_05_188988 reads the same two
 *   bytes of D_001E332C at level start to resume a fight in progress. The
 *   meaning of state 3, of the event id and the use of func_0036E8 and
 *   func_003718 as shakes come from other callers and are not proven here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1880E8; one complete USA placement
 */

/* LEVEL_05.REL:0x1880E8 */
typedef struct Actor {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x1E];
    int flags;
} Actor;

typedef struct SaveData {
    char pad00[0x10512];
    unsigned char open;
    unsigned char used;
} SaveData;

extern SaveData *D_001E332C;

extern int func_019E40(int a, int b);
extern void func_0036E8(int a, int b, float x, float y);
extern void func_003718(int a, int b, float x, float y);
extern int func_186E08(Actor *actor);
extern void func_1865E8(Actor *actor, int state);

void func_1880E8(Actor *actor)
{
    if (actor->state == 11) {
        D_001E332C->open = 0;
        D_001E332C->used = 0;
        func_019E40(6, 1);
    } else if (actor->state == 3) {
        func_0036E8(80, 3, 14.0f, 1.0f);
        func_003718(80, 3, 2.0f, 1.0f);
        actor->flags &= ~0x10;
        func_1865E8(actor, func_186E08(actor));
    }
}
