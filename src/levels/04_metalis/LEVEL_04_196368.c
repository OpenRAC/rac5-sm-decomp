typedef struct {
    unsigned char pad_00[0x45];
    unsigned char disabled;
    unsigned char pad_46[0x1E];
    unsigned int flags;
} Actor;

int func_196368(Actor *actor, void *event_data, int event)
{
    if (actor->disabled)
        return 1;
    if (event == 1)
        actor->flags |= 0x00200000;
    return 0;
}
