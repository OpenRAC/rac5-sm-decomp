typedef struct {
    char pad00[0x4C];
    char state[12];
} ActorData;

typedef struct {
    char pad00[0x58];
    ActorData *data;
} Actor;

extern int func_02A968(unsigned int bit);
extern void func_07B5F0(Actor *actor, void *state);

void func_1AC008(Actor *actor)
{
    ActorData *data = actor->data;
    if (func_02A968(9) != 0)
        func_07B5F0(actor, data->state);
}
