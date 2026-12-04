/* USA LEVEL_24.REL at 0x199F48. All 96 bytes linked exactly at the scoped
 * placement. Reconcile the accepted transform wrapper pointer types before
 * running the full-program gate.
 */
typedef struct {
    float matrix[16];
    char pad40[0x24];
    int flags;
} AttachedObject;

typedef struct {
    char pad00[8];
    AttachedObject *attached;
} TreehouseState;

typedef struct {
    char pad00[0x58];
    TreehouseState *state;
    char pad5C[8];
    int flags;
} TreehouseActor;

extern float func_077698(void *actor, void *matrix, int index);

void func_199F48(TreehouseActor *actor)
{
    TreehouseState *state = actor->state;

    if (state->attached != 0) {
        if (actor->flags & 0x200) {
            state->attached->flags &= ~0x20;
            func_077698(actor, state->attached->matrix, 0x27);
        } else {
            state->attached->flags |= 0x20;
        }
    }
}
