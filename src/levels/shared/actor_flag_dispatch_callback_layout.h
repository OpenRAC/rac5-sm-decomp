typedef struct {
    char pad00[0x2C];
    float vector[3];
} ActorData;

typedef struct Actor {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    ActorData *data;
    char pad5C[8];
    unsigned int flags;
} Actor;

struct O07C670;
extern void func_16EAA0(Actor *actor);
extern void func_076268(struct O07C670 *o, int notify);
extern void func_076C78(void *actor, float *vector, int id);
