/* Resolve the actor's stored level offsets and mark the links initialized. */
typedef struct Target {
    unsigned char prefix[0x40];
    int present;
} Target;

typedef struct {
    unsigned char *first;
    unsigned char *second;
    Target *third;
    Target *fourth;
    unsigned char pad10[4];
    unsigned char *last;
} Links;

typedef struct {
    unsigned char prefix[0x54];
    Links *links;
    unsigned char pad58[0x0C];
    unsigned int flags;
} Actor;

extern unsigned char *D_001F5E14;

void func_19AEC8(Actor *actor)
{
    Links *links = actor->links;
    Target *target;

    if (links->first != 0)
        links->first = D_001F5E14 + (unsigned int)links->first;
    if (links->second != 0)
        links->second = D_001F5E14 + (unsigned int)links->second;
    if (links->last != 0)
        links->last = D_001F5E14 + (unsigned int)links->last;
    if (links->third != 0) {
        target = (Target *)(D_001F5E14 + (unsigned int)links->third);
        if (!target->present)
            links->third = 0;
        else
            links->third = target;
    }
    if (links->fourth != 0) {
        target = (Target *)(D_001F5E14 + (unsigned int)links->fourth);
        if (!target->present)
            links->fourth = 0;
        else
            links->fourth = target;
    }
    actor->flags |= 0x10;
}
