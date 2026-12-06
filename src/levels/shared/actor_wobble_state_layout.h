typedef struct Wob Wob;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    char *parts;
} Actor;

extern void func_1F4D40(void *block, int enabled);
extern void func_1F4960(Wob *part, int frozen);
