/* Finds or allocates the actor associated with a player.
 * USA LEVEL_19.REL at 0x177278. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_19.REL at 0x177278, 380/396 bytes, 88 differing words, first at
 * +0x14.
 * The first scan requires the low three flags to be 1. The retail increment
 * path in that scan depends on a bit test that the preceding filter already
 * resolves. Reopen with the caller pointer contract and evidence for the two
 * definition scans.
 */
typedef struct Player Player;
typedef struct Actor Actor;

typedef struct {
    char pad0[0x40];
    unsigned short activeCount;
} Model;

typedef struct {
    Player *player;
} State;

struct Actor {
    char pad0[0x40];
    Model *model;
    char pad44[0x14];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
};

typedef struct {
    char pad0[0xC];
    Actor *actors;
    char pad10[0x14];
    unsigned int type;
    char pad28[8];
    unsigned int count;
    char pad34[0x10];
} Definition;

typedef struct {
    char pad0[0x34];
    Definition *definitions;
    unsigned int count;
} World;

extern World *D_001B5A20;
extern Actor *func_06F898(Definition *definition, unsigned int key, const void *config, int flags);

static __inline__ Definition *FindDefinition(World *world)
{
    unsigned int i;

    for (i = 0; i < world->count; ++i) {
        if (world->definitions[i].type == 0x7D98850E)
            return &world->definitions[i];
    }
    return 0;
}

Actor *func_177278(Player *player)
{
    Definition *definition = FindDefinition(D_001B5A20);
    Actor *actor;
    Actor *end;

    if (definition == 0)
        return 0;

    actor = definition->actors;
    end = actor + definition->count;
    for (; actor != end; ++actor) {
        unsigned int state = actor->flags & 7;
        if (state == 1 && actor->state->player == player) {
            if ((actor->flags & 1) != state && actor->model != 0)
                ++actor->model->activeCount;
            actor->flags = (actor->flags & ~1U) | 1;
            return actor;
        }
    }

    definition = FindDefinition(D_001B5A20);
    if (definition == 0)
        return 0;
    actor = func_06F898(definition, 0, 0, 0xFF);
    if (actor != 0)
        actor->state->player = player;
    return actor;
}
