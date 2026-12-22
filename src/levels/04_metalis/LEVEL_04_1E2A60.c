/* RAC5 role
 * Symbol: func_1E2A60
 * Name: StartShockTail
 * Kind: inferred
 * Subsystem: Weapon / Shock effect
 * Confidence: medium
 * Behavior: Starts a positional sound for an object and keeps its voice
 *   handle at +0x88. The sound record is D_003B3DF4 when bit 0 of the flags
 *   word of the attached state is set and D_003B3DF8 otherwise; nothing is
 *   started when the record is missing. It then clears the counter at +0xCC,
 *   sets the active byte at +0xD0 and fills the two swing records at +0xB0 and
 *   +0x94. The third and fourth parameters are not read.
 * Evidence: func_083E30 receives the object, the sound record, the handle
 *   and the four positional values. func_0F0498 fills a six float record that
 *   includes two random angles. The two callers pass the position of the
 *   target object and a parameter record. The name of the weapon is taken from
 *   the neighbouring code and is not proven.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1E2A60; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1E2A60 */
typedef struct Voice Voice;

typedef struct State {
    char pad_00[0x40];
    unsigned int flags;
} State;

typedef struct Link {
    char pad_00[0x10];
    State *state;
} Link;

typedef struct Obj {
    char pad_00[0x40];
    Link *link;
} Obj;

typedef struct Sound {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct Swing {
    float values[6];
} Swing;

typedef struct Tail {
    char pad_00[0x88];
    Voice *voice;
    char pad_8C[8];
    Swing small;
    char pad_AC[4];
    Swing large;
    char pad_C8[4];
    int count;
    unsigned char active;
} Tail;

extern Sound *D_003B3DF4;
extern Sound *D_003B3DF8;
extern void func_083E30(Obj *o, int sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_0F0498(Swing *swing, float a, float b, float c, float d);

static __inline__ void StartSound(Obj *o, Sound *sound, Voice **handle)
{
    if (sound != 0)
        func_083E30(o, (int)sound, handle, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

void func_1E2A60(Tail *tail, Obj *o, float *position, void *source)
{
    if (o->link->state->flags & 1)
        StartSound(o, D_003B3DF4, &tail->voice);
    else
        StartSound(o, D_003B3DF8, &tail->voice);
    tail->count = 0;
    tail->active = 1;
    func_0F0498(&tail->large, 0.41887906193733215f, 0.1f, 0.2f, 0.41887906193733215f);
    func_0F0498(&tail->small, -0.20943953096866608f, 0.05f, 0.1f, 0.10471976548433304f);
}
