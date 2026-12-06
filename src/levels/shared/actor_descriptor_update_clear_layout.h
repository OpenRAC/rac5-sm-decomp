typedef struct Actor Actor;

typedef struct {
    char pad00[0xDC];
    void (*update)(Actor *);
} ActorClass;

struct Actor {
    char pad00[0x48];
    ActorClass *descriptor;
};

extern char D_0020F330[];
extern char D_0020F360[];
extern void func_073190(Actor *, char *, char *);
