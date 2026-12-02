/* USA LEVEL_07:0x1B75C0. Release the actor's links, restore the state saved
 * during registration, and reinitialize the actor. The pinned GNU EE route
 * links all 60 bytes. Reopen after the registrar, producers and dispatcher
 * agree on the callback type at both shared placements. */
typedef struct Actor {
    unsigned char reserved_00[0x45];
    unsigned char state;
} Actor;

extern void func_1B5520(char *actor);
extern int func_1B5260(Actor *actor);

void func_1B75C0(char *object, unsigned char state)
{
    Actor *actor = (Actor *)object;

    func_1B5520(object);
    actor->state = state;
    func_1B5260(actor);
}
