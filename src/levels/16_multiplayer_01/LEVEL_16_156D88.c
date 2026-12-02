/* LEVEL_16:0x156D88 -- calls a helper with two symbol addresses and stores its byte result. */
typedef struct RegistrarOwner RegistrarOwner;
typedef struct RegistrarTarget RegistrarTarget;
typedef RegistrarTarget *(*RegistrarGetTarget)(void *actor);
typedef void (*RegistrarTransition)(void *actor);

struct Ctl17 {
    char pad0[0x6C];
    unsigned char b6C;
};

struct Obj17 {
    char pad0[0x54];
    RegistrarOwner **p54;
    struct Ctl17 *p58;
};

extern RegistrarTarget *get_target(void *actor) __asm__("D_00154A50");
extern void start_transition(void *actor) __asm__("D_00157580");
extern int func_14AF78(RegistrarOwner *owner, void *actor, void *config,
                       RegistrarGetTarget get_target, RegistrarTransition transition,
                       float first, float second);

void func_156D88(struct Obj17 *a0)
{
    struct Ctl17 *s0;

    s0 = a0->p58;
    s0->b6C = func_14AF78(a0->p54[0], a0, a0->p54 + 1, get_target, start_transition, 0.5f, 1.0f);
}
