/* RAC5 role
 * Symbol: func_186E08
 * Name: ChooseNextBossState
 * Kind: inferred
 * Subsystem: Moby / Medical outpost boss
 * Confidence: medium
 * Behavior: Returns the state that follows the current one. A chance test,
 *   which is only made when flag 0x200000 is set, decides whether the actor
 *   advances. State 5 first restores the saved state. State 3 leads to 4;
 *   states 4 and 10 lead to 6 or to a new random attack, which is 4 or 10;
 *   states 6 and 7 lead to 8 or stay. State 8 depends on the last attack
 *   state: 4 leads to 6, 6 to 7, and 7 to 9 on the third repetition or else to
 *   a random attack; without advancing it returns the last attack state. Any
 *   other state is returned unchanged. Flag 0x200000 is cleared.
 * Evidence: The boss step function at LEVEL_05:0x1880E8 passes the result to
 *   the function that switches the actor's state. The chance compares a random
 *   number between 0 and 1 with 50, so it is always true as the code stands.
 *   What the single states show on screen is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x186E08; one complete USA placement
 */

/* LEVEL_05.REL:0x186E08 */
typedef struct {
    char pad00[0x44];
    unsigned char last_attack;
    char pad45;
    unsigned char repeats;
    char pad47;
    unsigned char resume_state;
} Data;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    Data *data;
    char pad5C[8];
    unsigned int flags;
} Actor;

extern int rand(void);

static __inline__ int Below(float limit)
{
    return (float)rand() * 4.6566123e-10f <= limit ? 1 : 0;
}

static __inline__ int Chance(float limit)
{
    unsigned char hit = Below(limit);

    return hit;
}

static __inline__ int PickAttack(void)
{
    return (rand() >> 30) ? 4 : 10;
}

static __inline__ int GetState(const Actor *actor)
{
    return actor->state;
}

int func_186E08(Actor *actor)
{
    Data *data = actor->data;
    int advance;
    int last;

    if (!(actor->flags & 0x200000) || Chance(50.0f))
        advance = 1;
    else
        advance = 0;
    if (GetState(actor) == 5) {
        actor->state = data->resume_state;
        data->resume_state = 0;
    }
    actor->flags &= ~0x200000;
    if (GetState(actor) == 3)
        return 4;
    if (GetState(actor) == 4 || GetState(actor) == 10)
        return advance ? 6 : PickAttack();
    if (GetState(actor) == 6)
        return advance ? 8 : 6;
    if (actor->state == 7)
        return advance ? 8 : actor->state;
    if (GetState(actor) == 8) {
        last = data->last_attack;
        if (!advance)
            return last;
        if (last == 4)
            return 6;
        if (last == 6)
            return 7;
        if (last == 7) {
            if (++data->repeats == 3)
                return 9;
            return PickAttack();
        }
    }
    return actor->state;
}
