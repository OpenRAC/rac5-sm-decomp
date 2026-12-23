/* RAC5 role
 * Symbol: func_16A280
 * Name: FindPolarizerTarget
 * Kind: descriptive
 * Subsystem: Multiplayer / Weapons
 * Confidence: medium
 * Behavior: Looks for the class with id 0xEEC6E8BF in the level's class
 *   table and walks its objects. It returns the third stored word of the state
 *   of the first object that is in use, has its active byte set and belongs to
 *   the given player, or 0 when there is none.
 * Evidence: The class table names 0xEEC6E8BF Polarizer. The state's first
 *   word is compared with the argument and the word at 0x0C is returned; the
 *   caller LEVEL_19:0x159030 reads the type tag of the result, so it is an
 *   object. That the first word is a player is inferred from the caller.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x16A280; one complete USA placement
 */

/* LEVEL_19.REL:0x16A280 */
typedef struct State State;

typedef struct {
    char pad00[0x46];
    unsigned char active;
    char pad47[0x11];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
} Moby;

struct State {
    void *player;
    char pad04[8];
    void *target;
};

typedef struct {
    char pad00[0xC];
    Moby *mobys;
    char pad10[0x14];
    unsigned int id;
    char pad28[8];
    int moby_count;
    char pad34[0x10];
} MobyClass;

typedef struct {
    char pad00[0x34];
    MobyClass *classes;
    unsigned int count;
} ClassTable;

extern ClassTable *D_001B5A20;

static __inline__ MobyClass *FindClass(ClassTable *table, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->classes[i].id == id)
            return &table->classes[i];
    }
    return 0;
}

void *func_16A280(void *player)
{
    unsigned int id = 0xEEC6E8BFu;
    MobyClass *moby_class = FindClass(D_001B5A20, id);
    Moby *moby;
    Moby *end;

    if (moby_class == 0)
        return 0;
    end = moby_class->mobys + moby_class->moby_count;
    for (moby = moby_class->mobys; moby != end; moby++) {
        if ((moby->flags & 7) == 1 && moby->active != 0) {
            State *state = moby->state;
            if (state->player == player)
                return state->target;
        }
    }
    return 0;
}
