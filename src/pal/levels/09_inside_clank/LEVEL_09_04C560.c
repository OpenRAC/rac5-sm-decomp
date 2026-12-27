/* RAC5 role
 * Symbol: func_04C560
 * Name: StartHeroStateAnimation
 * Kind: inferred
 * Subsystem: Hero / Animation
 * Confidence: medium
 * Behavior: Starts the animation of the requested state and records the
 *   state.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x04C6C0
 */

/* LEVEL_09.REL:0x04C6C0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    unsigned char unknown_00[8];
    float rate;
} AnimationNode;

typedef struct {
    unsigned char unknown_00[0x48];
    AnimationNode *node;
} AnimationObject;

typedef struct {
    unsigned char unknown_00[0x108];
    unsigned short state;
    unsigned short next_state;
    unsigned char unknown_10c[0x5c];
    int active;
    unsigned char unknown_16c[0x4c];
    float weight;
    unsigned char unknown_1bc[0x3e0];
    AnimationObject *animation_object;
    unsigned char unknown_5a0[0x66c];
    int requested_state;
} Actor;

extern int func_049F50(Actor *actor, int index, int restart, int enable, float blend, float offset);

void func_04C560(void *record)
{
    Actor *actor = record;

    if (actor->state == actor->requested_state)
        return;

    switch (actor->requested_state) {
    case 1:
        break;
    case 2:
        func_049F50(actor, 0x1c, 0, 1, 0.2f, 0.0f);
        break;
    case 3:
        if (func_049F50(actor, 0x1e, 0, 1, 0.2f, 0.0f))
            actor->animation_object->node->rate = 0.75f;
        break;
    case 4:
        if (func_049F50(actor, 0x1f, 0, 1, 0.2f, 0.0f))
            actor->animation_object->node->rate = 0.75f;
        break;
    case 5:
        if (func_049F50(actor, 0x1d, 0, 1, 0.1f, 0.0f))
            actor->animation_object->node->rate = 0.5f;
        break;
    case 6:
        actor->active = 1;
        actor->weight = (0.25f * STEP);
        func_049F50(actor, 4, 1, 1, 0.2f, 0.0f);
        break;
    }

    actor->state = actor->requested_state;
    actor->next_state = actor->requested_state;
}
