typedef struct {
    unsigned char reserved_00[0x2c];
    void *manager;
} Owner;

typedef struct {
    unsigned char reserved_00[0x24];
    float x;
    float z;
    unsigned char reserved_2c[0x7c];
    unsigned char slot;
    unsigned char state;
} ActorState;

typedef struct {
    unsigned char reserved_00[0x30];
    float x, y, z;
    unsigned char reserved_3c[9];
    unsigned char state;
    unsigned char reserved_46[0xe];
    Owner *owner;
    ActorState *runtime;
} Actor;

extern int func_1751A8(void *manager, void *owner, int extra, float first, float second);
extern int func_1C3468(char *actor);
extern void func_1C2FF8(void *actor, int state);

void func_1C3398(Actor *actor)
{
    Owner *owner = actor->owner;
    ActorState *runtime = actor->runtime;

    if (actor->state == 0 || actor->state == 7) {
        runtime->state = 7;
        runtime->x = actor->x;
        runtime->z = actor->z;
        runtime->slot = func_1751A8(owner->manager, actor, (int)owner, 0.5f, 0.75f);
        func_1C2FF8(actor, func_1C3468((char *)actor));
    }
}
