/* Update effect time for an actor when mode bit nine is set. */
typedef struct HookRuntime {
    unsigned char reserved_00[0x0c];
    float effect_time;
} HookRuntime;

typedef struct HookActor {
    unsigned char reserved_00[0x58];
    HookRuntime *runtime;
} HookActor;

extern int func_02A3F0(unsigned int bit);
extern void func_0744D8(void *actor, void *state);

void func_18DD38(void *actor_ptr)
{
    HookActor *actor = actor_ptr;
    HookRuntime *runtime = actor->runtime;

    if (func_02A3F0(9) != 0) {
        func_0744D8(actor, &runtime->effect_time);
    }
}
