typedef struct {
    char pad00[0x3C];
    int enabled;
} Link;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    Link *link;
    char pad58[4];
    void *target;
    char pad60[0x10];
    int value_70;
} Actor;

extern void func_027F90(void *target);
