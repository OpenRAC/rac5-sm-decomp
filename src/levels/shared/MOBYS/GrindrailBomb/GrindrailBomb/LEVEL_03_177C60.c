/* LEVEL_03:0x177C60 -- allocate and initialize one record per list entry. */
typedef struct {
    char pad00[4];
    char *entries;
    unsigned char pad08[0x34];
    unsigned char count;
} Holder;

typedef struct {
    int pad0;
    int value;
} Arg;

extern char D_0023AE40[];
struct ObjectRecord { char bytes[0xCC]; };
extern struct ObjectRecord *D_003B0D40;

extern void *func_10D468(int size, int zero, char *file, int line);
extern void func_177C18(char *obj, Arg *arg);

void func_177C60(void *object)
{
    Holder *h = object;
    char *entry = h->entries;
    unsigned int count = h->count;
    unsigned int i;
    struct ObjectRecord *block;

    block = func_10D468(count * 0xCC, 0, D_0023AE40, 0x1B3);
    D_003B0D40 = block;
    for (i = 0; i != count; i++) {
        func_177C18((char *)(D_003B0D40 + i), (Arg *)(entry + i * 0x34));
    }
}
