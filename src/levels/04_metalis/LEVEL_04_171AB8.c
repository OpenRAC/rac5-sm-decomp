struct Target;
typedef void (*ArrivalCallback)(struct Target *target, int mode);

struct Pickup;
extern int func_16F7D0(struct Pickup *pickup, struct Target *target, ArrivalCallback arrive, int mode);

int func_171AB8(char *record, struct Target *target, ArrivalCallback arrive, int mode)
{
    char *value = *(char **)(record + 0x58);
    struct Pickup *pickup = *(struct Pickup **)(value + 100);
    if (pickup == 0)
        return 0;
    return func_16F7D0(pickup, target, arrive, mode);
}
