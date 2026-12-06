typedef struct {
    char pad00[0x45];
    unsigned char state;
} Actor;

extern int func_0BD748(int request, int flags);

void func_1902D8(void *context)
{
    Actor *actor = context;
    func_0BD748(0x10, 0);
    actor->state = 1;
}
