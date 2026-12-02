/* USA LEVEL_10:0x1AAE30, 52 bytes.
 * The +0xDC callback updates the attached actor unless its state is one.
 * The pinned link and first difference are pending a working WSL transport.
 */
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

void func_1AAE30(Actor *actor)
{
    AttachedActor *attached = actor->state->attached;

    if (attached->state != 1)
        func_07D5E8(actor, attached, D_0023429C);
}
