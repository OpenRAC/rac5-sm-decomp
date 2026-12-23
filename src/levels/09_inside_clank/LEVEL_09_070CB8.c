/* RAC5 role
 * Symbol: func_070CB8
 * Name: StartTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Starts a timed effect on an object unless all 16 slots are in
 *   use. The next slot receives the owner, the duration in frames (45 when the
 *   given duration is 0), the strength, the hit class and two more words, and
 *   saves the update function of the object. An old voice of the slot is
 *   stopped, the start sound is played when it is loaded, and func_0715D8
 *   becomes the update function of the object.
 * Evidence: The caller LEVEL_01:0x074340 passes hit class and damage from
 *   the attack table. func_07D5B8 stops a positional sound, func_07D450 plays
 *   one with four values of the sound record D_001DFEB8, and func_1D50E0
 *   converts a float to an unsigned number. The meaning of the words +0x0C,
 *   +0x18 and +0x1C of a slot is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x070CB8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x070CB8 */
typedef struct {
    char pad_00[0x14];
    float inner_range;
    float outer_range;
    float volume;
    float pitch;
} Sound;

typedef struct {
    char pad_00[0xDC];
    void (*update)(void *object);
} Class;

typedef struct {
    char pad_00[0x48];
    Class *class_48;
} Obj;

typedef struct {
    Obj *owner;
    void (*update)(void *object);
    unsigned int frames;
    int unknown_0C;
    float strength;
    int hit_class;
    int cause;
    int extra;
    char *voice;
} Slot;

extern struct {
    int value;
} D_001DFEB4;
extern Sound *D_001DFEB8;
extern Slot D_002215A0[16];

extern void func_0715D8(void *object);
extern void func_07D450(Obj *o, Sound *sound, char **voice, int loop, int c4, int b1, unsigned char priority, int b0, float f0, float f1, float f2, float f3);
extern void func_07D5B8(char *voice);
extern unsigned int func_1D50E0(float value);

/* The conversion of a float to an unsigned number, which is a library call. */
#define TO_UNSIGNED(value) ({ unsigned int converted = func_1D50E0(value); converted; })

static __inline__ void Play(Obj *o, Sound *sound, char **voice)
{
    if (sound != 0)
        func_07D450(o, sound, voice, 0, 0, 0, 0, 1, sound->inner_range, sound->outer_range, sound->volume, sound->pitch);
}

void func_070CB8(Obj *o, int cause, int extra, float strength, float duration, int hit_class)
{
    if (D_001DFEB4.value == 16)
        return;
    if (duration == 0.0f)
        D_002215A0[D_001DFEB4.value].frames = 45;
    else
        D_002215A0[D_001DFEB4.value].frames = TO_UNSIGNED(duration);
    D_002215A0[D_001DFEB4.value].owner = o;
    D_002215A0[D_001DFEB4.value].strength = strength;
    D_002215A0[D_001DFEB4.value].hit_class = hit_class;
    D_002215A0[D_001DFEB4.value].unknown_0C = 0;
    D_002215A0[D_001DFEB4.value].update = o->class_48->update;
    D_002215A0[D_001DFEB4.value].cause = cause;
    D_002215A0[D_001DFEB4.value].extra = extra;
    if (D_002215A0[D_001DFEB4.value].voice != 0) {
        func_07D5B8(D_002215A0[D_001DFEB4.value].voice);
        D_002215A0[D_001DFEB4.value].voice = 0;
    }
    Play(o, D_001DFEB8, &D_002215A0[D_001DFEB4.value].voice);
    o->class_48->update = func_0715D8;
    D_001DFEB4.value++;
}
