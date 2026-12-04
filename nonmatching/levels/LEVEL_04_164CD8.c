/* USA LEVEL_04:164CD8 and LEVEL_08:16BA68.
 * The actor's update hook initializes its state once.
 * The first helper may use the same actor pointer as the second.

 * Pinned link pending. Check both local helper bindings when replaying this body.
 */
typedef struct {
    char pad_00[0x184];
    unsigned char initialized;
} InitState;

typedef struct {
    char pad_00[0x58];
    InitState *state;
} Obj;

extern void func_032EB8(Obj *obj);
extern void func_0338E0(Obj *obj);

void func_164CD8(Obj *obj)
{
    InitState *state;

    state = obj->state;
    if (state->initialized == 0) {
        state->initialized = 1;
        func_032EB8(obj);
        func_0338E0(obj);
    }
}
