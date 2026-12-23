/* RAC5 role
 * Symbol: func_159D88
 * Name: DamageCannonPart
 * Kind: inferred
 * Subsystem: Multiplayer / Cannon object
 * Confidence: medium
 * Behavior: Handles a hit on a cannon. When func_111BF0 answers nonzero and
 *   the team byte of the cannon is not 1, it collects the parts that are
 *   active and in neither state 5 nor 6, picks one at random, puts it in state
 *   5 with a timer of 0.25 seconds and stops its sound. When there is no such
 *   part, or in the other modes, it takes one from the life count, adds one to
 *   the loss count, calls func_15C308 and, with one life left, sends message
 *   0x696 or 0x695 to players 0 and 1.
 * Evidence: The accepted LEVEL_18_15EBB8 calls it with the cannon that a
 *   shot hit. The callee that stops the sound is SND_StopPositionalSound.
 *   States 5 and 6 are excluded together, which suits a part that is dying or
 *   dead. Which mode func_111BF0 tests is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x159D88; one complete USA placement
 */

/* LEVEL_18.REL:0x159D88 */
typedef struct {
    int current;
} StateMachine;

typedef struct {
    char pad_00[0x40];
    StateMachine state;
    int active;
    char pad_48[0x18];
    float timer;
    char pad_64[0xC];
    void *sound;
} Part;

typedef struct {
    char pad_00[4];
    Part parts[3];
    char pad_160[0x28];
    signed char lives;
    signed char losses;
} Data;

typedef struct {
    char pad_00[0x18];
    unsigned char team;
} Config;

typedef struct {
    char pad_00[0x54];
    Config *config;
    Data *data;
} Cannon;

typedef struct {
    unsigned char value;
} Flag;

extern char D_001D61F0[];
extern char D_001D6210[];

extern int rand(void);
extern unsigned int func_111BF0(void);
extern void func_15C308(Cannon *cannon);
extern void func_0A6F20(int index, int text, int id);
extern void SND_StopPositionalSound(void *sound, int release) __asm__("SND_StopPositionalSound__FP14SND_Positionalb");

/* Announces a line to one player. */
#define ANNOUNCE(player, text, id) do { func_0A6F20(player, (int)text, id); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */

static __inline__ Flag MakeFlag(int value)
{
    Flag flag;

    flag.value = value;
    return flag;
}

static __inline__ int GetState(const StateMachine *machine)
{
    return machine->current;
}

static __inline__ Flag IsAlive(const Data *data, unsigned int i)
{
    if (data->parts[i].active != 0) {
        int state = GetState(&data->parts[i].state);

        if (state == 5)
            return MakeFlag(0);
        if (state == 6)
            return MakeFlag(0);
        return MakeFlag(1);
    }
    return MakeFlag(0);
}

static __inline__ int CollectAlive(const Data *data, int *alive)
{
    int count = 0;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (IsAlive(data, i).value) {
            alive[count] = i;
            count++;
        }
    }
    return count;
}

static __inline__ void StopSound(void **sound)
{
    if (*sound != 0) {
        SND_StopPositionalSound(*sound, 1);
        *sound = 0;
    }
}

static __inline__ void SetPart(Data *data, int index, int state, float timer)
{
    Part *part = &data->parts[index];

    part->state.current = state;
    part->timer = timer;
    StopSound(&part->sound);
}

void func_159D88(Cannon *cannon)
{
    Data *data = cannon->data;
    Config *config = cannon->config;
    int alive[3];
    int count;
    int i;

    if (func_111BF0() != 0 && config->team != 1) {
        count = CollectAlive(data, alive);
        if (count != 0) {
            SetPart(data, alive[rand() % count], 5, 0.25f);
            return;
        }
    }
    data->lives--;
    data->losses++;
    func_15C308(cannon);
    if (data->lives == 1) {
        for (i = 0; i < 2; i++) {
            if (config->team == 0)
                ANNOUNCE(i, D_001D61F0, 0x696);
            else
                ANNOUNCE(i, D_001D6210, 0x695);
        }
    }
}
