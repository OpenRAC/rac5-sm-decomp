typedef struct Actor Actor;

typedef struct {
    Actor *child;
} ActorData;

struct Actor {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    ActorData *data;
    char pad5C[8];
    unsigned int flags;
};

extern char D_0024C650[];
extern int D_0022F770;
extern int func_025A80(unsigned int entry, int enabled, int mode, int flags);
extern void func_0244F0(char *object, int value);
extern int func_139650(int value);

void func_1D3A90(void *context)
{
    Actor *actor = context;
    actor->flags |= 0x20;
    actor->data->child->flags |= 0x20;
    actor->state = 2;
    func_025A80(0x11, 1, -1, 1);
    func_0244F0(D_0024C650, 0x11);
    func_139650(D_0022F770);
}
