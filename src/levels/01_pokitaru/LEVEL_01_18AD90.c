/* Resolve the HelpManager configuration and clear its runtime state. */

typedef struct {
    unsigned char pad00[0x54];
    unsigned int *config;
    void *state;
} HelpManager;

typedef struct {
    unsigned char pad00[0x40];
    void *handlers;
} HelpTarget;

extern unsigned char *D_00206D94;
extern void *memset(void *destination, int value, unsigned int bytes);

static __inline__ int rebase(unsigned int *field)
{
    unsigned int offset = *field;
    if (offset == 0) {
        return 0;
    }
    *field = (unsigned int)(D_00206D94 + offset);
    return 1;
}

static __inline__ int rebaseTarget(unsigned int *field)
{
    unsigned int offset = *field;
    HelpTarget *target;

    if (offset == 0) {
        return 0;
    }
    target = (HelpTarget *)(D_00206D94 + offset);
    if (target->handlers == 0) {
        *field = 0;
        return 0;
    }
    *field = (unsigned int)target;
    return 1;
}

int func_18AD90(HelpManager *object)
{
    unsigned int *config = object->config;

    if (!rebase(&config[0])) {
        return 0;
    }
    if (!rebaseTarget(&config[1])) {
        return 0;
    }
    if (!rebase(&config[2])) {
        return 0;
    }
    if (!rebase(&config[3])) {
        return 0;
    }
    if (!rebase(&config[4])) {
        return 0;
    }
    if (!rebase(&config[5])) {
        return 0;
    }
    if (!rebase(&config[6])) {
        return 0;
    }
    if (!rebaseTarget(&config[7])) {
        return 0;
    }
    if (!rebase(&config[8])) {
        return 0;
    }
    if (!rebase(&config[9])) {
        return 0;
    }
    memset(object->state, 0, 0x28);
    return 1;
}
