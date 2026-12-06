typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    char pad00[0x10];
    float amount;
} Scale;

typedef struct {
    char pad00[0x1C];
    Scale *scale;
} Template;

typedef struct {
    char pad00[4];
    Template *template;
    char pad08[0x2C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Sequence;

typedef struct {
    char pad00[0x24];
    Vector position;
} ActorData;

typedef struct {
    char pad00[0x40];
    Sequence *sequence;
    unsigned char index;
    unsigned char state;
    char pad46[0x12];
    ActorData *data;
} Actor;

struct O07C670;
extern char *func_08BD68(unsigned int index, int enabled);
extern int func_07CAB8(char *actor, int notify);
extern void func_17B608(float *actor);
extern void func_07C670(struct O07C670 *actor, int notify);
