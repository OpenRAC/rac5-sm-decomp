/* LEVEL_08:0x1FABB8 -- placement copy of LEVEL_04_1D5C38.c: calls a helper for each pointer in an array until one reports success. */

struct Target;
typedef void (*ArrivalCallback)(struct Target *target, int mode);

int func_17CE60(char *record, struct Target *target, ArrivalCallback arrive, int mode);

int func_1FABB8(char *a0, struct Target *target, ArrivalCallback arrive, int mode)
{
    char *obj;
    char **p;
    int i;

    i = 0;
    obj = *(char **)(a0 + 0x58);
    a0 = *(char **)(a0 + 0x54);
    if (*(unsigned char *)(obj + 0x49) == 0) {
        return 0;
    }
    p = (char **)(a0 + 0x50);
    do {
        if (func_17CE60(*p, target, arrive, mode) != 0) {
            return 1;
        }
        i++;
        p++;
    } while ((unsigned int)i < *(unsigned char *)(obj + 0x49));
    return 0;
}
