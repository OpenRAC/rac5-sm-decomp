/* USA LEVEL_01:0x04FE70. Applies the requested actor state and updates both state halfwords.
   Pinned build: 384/384 code bytes, 2 different words from +0x168, and the table matches.
   Revisit source ordering for the two halfword stores after verifying the adjacent state fields. */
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

extern int func_04DA70(Actor *actor, int index, int restart, int enable, float blend, float offset);

void func_04FE70(void *record)
{
    Actor *actor = record;

    if (actor->state == actor->requested_state)
        return;

    switch (actor->requested_state) {
    case 1:
        break;
    case 2:
        func_04DA70(actor, 0x1c, 0, 1, 0.2f, 0.0f);
        break;
    case 3:
        if (func_04DA70(actor, 0x1e, 0, 1, 0.2f, 0.0f))
            actor->animation_object->node->rate = 0.75f;
        break;
    case 4:
        if (func_04DA70(actor, 0x1f, 0, 1, 0.2f, 0.0f))
            actor->animation_object->node->rate = 0.75f;
        break;
    case 5:
        if (func_04DA70(actor, 0x1d, 0, 1, 0.1f, 0.0f))
            actor->animation_object->node->rate = 0.5f;
        break;
    case 6:
        actor->active = 1;
        actor->weight = 0.25f;
        func_04DA70(actor, 4, 1, 1, 0.2f, 0.0f);
        break;
    }

    actor->next_state = (unsigned short)actor->requested_state;
    actor->state = (unsigned short)actor->requested_state;
}
