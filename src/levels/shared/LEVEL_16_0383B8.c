typedef struct {
    char pad_00[0xFC];
    int tag;
} Actor;

typedef struct {
    char pad_00[0x58];
    const Actor *const *target;
} TagContext;

extern unsigned int func_1157B0(void);
extern int func_114718(int value);

typedef struct { unsigned char allowed; } TagCheckResult;

int func_0383B8(const void *actor_pointer, const void *other_pointer)
{
    const Actor *actor = actor_pointer;
    const TagContext *other = other_pointer;
    TagCheckResult result;

    result.allowed = 0;
    if ((*other->target)->tag != actor->tag || func_1157B0() != 0) {
        if (func_114718((int)actor) == 0)
            result.allowed = 1;
    }
    return result.allowed;
}
