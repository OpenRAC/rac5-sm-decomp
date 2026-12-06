typedef struct Actor {
    char pad00[0x45];
    unsigned char state;
} Actor;
extern void func_1B22A0(char *object, int state, int mode);

void func_1B4230(void *context)
{
    Actor *actor = context;
    func_1B22A0((char *)actor, actor->state, 2);
}
