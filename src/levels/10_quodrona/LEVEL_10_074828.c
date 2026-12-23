/* RAC5 role
 * Symbol: func_074828
 * Name: StartTimedEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Starts a timed effect on an object unless all 16 slots are in
 *   use. The next slot receives the owner, the duration in frames (45 when the
 *   given duration is 0), the strength, the hit class and two more words, and
 *   saves the update function of the object. An old voice of the slot is
 *   stopped, the start sound is played when it is loaded, and func_075148
 *   becomes the update function of the object.
 * Evidence: The caller LEVEL_01:0x074340 passes hit class and damage from
 *   the attack table. func_081168 stops a positional sound, func_081000 plays
 *   one with four values of the sound record D_001FF0B8, and func_1F42D0
 *   converts a float to an unsigned number. The meaning of the words +0x0C,
 *   +0x18 and +0x1C of a slot is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x074828; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x074828 */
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
} D_001FF0B4;
extern Sound *D_001FF0B8;
extern Slot D_00243220[16];

extern void func_075148(void *object);
extern void func_081000(Obj *o, Sound *sound, char **voice, int loop, int c4, int b1, unsigned char priority, int b0, float f0, float f1, float f2, float f3);
extern void func_081168(char *voice);
extern unsigned int func_1F42D0(float value);

/* The conversion of a float to an unsigned number, which is a library call. */
#define TO_UNSIGNED(value) ({ unsigned int converted = func_1F42D0(value); converted; })

static __inline__ void Play(Obj *o, Sound *sound, char **voice)
{
    if (sound != 0)
        func_081000(o, sound, voice, 0, 0, 0, 0, 1, sound->inner_range, sound->outer_range, sound->volume, sound->pitch);
}

void func_074828(Obj *o, int cause, int extra, float strength, float duration, int hit_class)
{
    if (D_001FF0B4.value == 16)
        return;
    if (duration == 0.0f)
        D_00243220[D_001FF0B4.value].frames = 45;
    else
        D_00243220[D_001FF0B4.value].frames = TO_UNSIGNED(duration);
    D_00243220[D_001FF0B4.value].owner = o;
    D_00243220[D_001FF0B4.value].strength = strength;
    D_00243220[D_001FF0B4.value].hit_class = hit_class;
    D_00243220[D_001FF0B4.value].unknown_0C = 0;
    D_00243220[D_001FF0B4.value].update = o->class_48->update;
    D_00243220[D_001FF0B4.value].cause = cause;
    D_00243220[D_001FF0B4.value].extra = extra;
    if (D_00243220[D_001FF0B4.value].voice != 0) {
        func_081168(D_00243220[D_001FF0B4.value].voice);
        D_00243220[D_001FF0B4.value].voice = 0;
    }
    Play(o, D_001FF0B8, &D_00243220[D_001FF0B4.value].voice);
    o->class_48->update = func_075148;
    D_001FF0B4.value++;
}
