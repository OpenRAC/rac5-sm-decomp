typedef struct {
    int entry;
} ActorInfo;

typedef struct {
    char pad00[0x54];
    ActorInfo *info;
} Actor;

extern int func_01A528(int entry, int enabled);
