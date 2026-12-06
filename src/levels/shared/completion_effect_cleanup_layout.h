typedef struct {
    char pad00[4];
    int entry;
    unsigned int effect;
} ActorInfo;

typedef struct {
    char pad00[0x54];
    ActorInfo *info;
    char pad58[8];
    int request;
} Actor;

struct O07C670;
extern int D_0021A7F0;
extern void func_018178(void);
extern void func_019590(void);
extern int func_0276A8(unsigned int index, int enabled);
extern void func_027DE8(int value, int request, int enabled);
extern int func_01A8A8(int entry, int enabled);
extern void func_07C670(struct O07C670 *obj, int notify);
