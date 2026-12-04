/* USA LEVEL_04:0x1BCDE8. Starts the state animation and records the new actor state.
   The representative code and 24-byte switch table link exactly in isolation.
   Confirm the other module's animation bindings and reconcile the actor declaration before promotion. */
typedef struct {
    unsigned char unknown_00[0x45];
    unsigned char state;
    unsigned char cycle;
} Actor;

extern int func_0802A0(char *actor);
extern void func_080188(Actor *actor, unsigned int index, float blend, int restart, int enable, float offset);

void func_1BCDE8(Actor *actor, unsigned char old_state, unsigned char state)
{
    if (old_state == state)
        return;

    switch (state) {
    case 0:
        func_080188(actor, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 1:
        func_080188(actor, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 2:
        if (func_0802A0((char *)actor) != 1)
            func_080188(actor, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 3:
        actor->cycle = 0;
        func_080188(actor, 3, 0.15f, 0, 1, 0.0f);
        break;
    case 5:
        actor->cycle = 0;
        func_080188(actor, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        actor->cycle = 0;
        func_080188(actor, 4, 0.15f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}
