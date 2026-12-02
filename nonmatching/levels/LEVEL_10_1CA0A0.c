/* USA LEVEL_10, 0x1CA0A0, 396-byte body.
 * Isolated SN link with pinned/gnu-ee-trial and -O2 -G0.
 * 392 linked bytes, 79 differing words, first difference +0xC.
 * Recover the factory caller register lifetimes, then compare the inlined
 * lookup and ten-slot ring update.
 */
typedef struct { char pad[0x24]; unsigned int tag; char gap[0x1C]; } Entry;
typedef struct { char pad[0x34]; Entry *entries; unsigned int count; } Global;
extern Global *D_0020F9F0;

static inline Entry *find_entry(Global *global, unsigned int tag)
{
    unsigned int i;
    for (i = 0; i < global->count; i++)
        if (global->entries[i].tag == tag)
            return &global->entries[i];
    return 0;
}


typedef struct Voice Voice;
typedef struct { float x, y, z; } Vec3;
typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0xA];
    unsigned char state;
    char pad47[0x1D];
    unsigned int flags;
} SpawnFields;
typedef struct { int count; Vec3 *positions; } Positions;
typedef struct { Positions *table; } OwnerState;
typedef struct {
    SpawnFields *children[10];
    Voice *voices[10];
    char pad50[4];
    int next;
} Ring;
typedef struct {
    char pad00[0x54];
    OwnerState *state;
    Ring *ring;
    char pad5C[0x14];
    float time;
} Owner;
typedef struct {
    char pad00[0x14];
    float a, b, c, d;
} SoundSettings;

extern char D_00220D40[];
extern SoundSettings *D_003A1E90;
extern SpawnFields *func_07CB88(Entry *, unsigned int, void *, int);
extern void func_081000(SpawnFields *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);

void func_1CA0A0(Owner *owner)
{
    OwnerState *state = owner->state;
    Ring *ring = owner->ring;
    Entry *entry = find_entry(D_0020F9F0, 0x69657FF4);
    SpawnFields *child;
    SoundSettings *sound;
    const Vec3 *pos;

    if (entry == 0)
        child = 0;
    else
        child = func_07CB88(entry, 0x33405874, D_00220D40, 1);
    sound = D_003A1E90;
    if (sound != 0)
        func_081000(child, (int)sound, &ring->voices[ring->next], 0, 0, 0, 0, 1,
                    sound->a, sound->b, sound->c, sound->d);
    child->state = 0;
    child->flags |= 0x00400000;
    pos = state->table->positions;
    child->position.x = pos->x;
    child->position.y = pos->y;
    child->position.z = pos->z;
    child->position.z -= 27.0f;
    owner->time = 162.0f;
    ring->children[ring->next] = child;
    ring->next = (ring->next + 1) % 10;
}
