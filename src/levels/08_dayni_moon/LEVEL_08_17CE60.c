struct Target;
typedef void (*ArrivalCallback)(struct Target *target, int mode);

struct Pickup;
extern int func_17AB78(struct Pickup *pickup, struct Target *target, ArrivalCallback arrive, int mode);

int func_17CE60(char *record, struct Target *target, ArrivalCallback arrive, int mode)
{
    char *value = *(char **)(record + 0x58);
    struct Pickup *pickup = *(struct Pickup **)(value + 100);
    if (pickup == 0)
        return 0;
    return func_17AB78(pickup, target, arrive, mode);
}
