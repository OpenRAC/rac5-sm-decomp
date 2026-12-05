typedef struct {
    char reserved_00[0x45];
    unsigned char state;
} AttachedActor;

typedef struct {
    char reserved_00[0x6c];
    AttachedActor *attached;
} ParentState;

typedef struct {
    char reserved_00[0x58];
    ParentState *state;
} Actor;

extern int D_0023429C;
extern float func_07D5E8(void *actor, void *attached, int index);
