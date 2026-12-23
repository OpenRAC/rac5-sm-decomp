/* RAC5 role
 * Symbol: func_06FD50
 * Name: PlayAnimationEventSound
 * Kind: descriptive
 * Subsystem: Moby / Animation events
 * Confidence: high
 * Behavior: Handles a sound event of an animation. The class may handle the
 *   event itself. Type 1 is a footstep: it probes the ground, sets the
 *   material sound value and the side of the foot as sound registers and plays
 *   the sound. Type 0 plays a sound and starts a looping one only once. Type 3
 *   sets another register before it plays the sound. The sound of an event is
 *   looked up by its signature at the first use.
 * Evidence: LEVEL_16:0x070508 passes this function on while it walks over
 *   all animated objects. SND_SetGlobalSoundRegister and SND_IsLooping are
 *   named imports, func_105B48 finds a sound by signature and func_072BC8
 *   starts one at an object. The meaning of the register set for type 3 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x06FD50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x06FD50 */
/* LEVEL_16.REL:0x0706A0 -- plays the sound of an animation event: footsteps by ground material, loops once, others at once. */
typedef unsigned int u32;

typedef struct GDE_Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} GDE_Sound;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float normal[3];
    unsigned short flags;
    unsigned short material;
    char pad10[0x10];
} Contact;

typedef struct {
    u32 name;
    char pad04[8];
    signed char sound;
    char pad0D[3];
} Material;

typedef struct Event Event;
typedef struct Moby Moby;

typedef struct {
    char pad00[0x2C];
    int (*find_ground)(int mode, Vec4 *point, Contact *contact, Moby *moby);
    char pad30[0x14];
    int (*on_event)(Moby *moby, Event *event);
} Behavior;

typedef struct {
    char pad00[0x10];
    Behavior *behavior;
} Class;

struct Moby {
    char pad00[0x40];
    Class *cls;
    char pad44[0x20];
    int flags;
};

struct Event {
    char pad00[0xC];
    u32 type;
    u32 flags;
    u32 signature;
    GDE_Sound *sound;
};

extern Material *D_001B5D34;

extern void SND_SetGlobalSoundRegister(u32 index, signed char value, u32 delay) __asm__("SND_SetGlobalSoundRegister__FUiScUi");
extern int SND_IsLooping(const GDE_Sound *sound) __asm__("SND_IsLooping__FPC9GDE_Sound");
extern GDE_Sound *func_105B48(u32 signature);
extern u32 func_054E68(void);
extern void func_072BC8(Moby *moby, GDE_Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);

static inline GDE_Sound *GetSound(Event *event)
{
    if (!(event->flags & 0x80000000)) {
        event->sound = func_105B48(event->signature);
        event->flags |= 0x80000000;
    }
    return event->sound;
}

static inline void PlaySound(Moby *moby, GDE_Sound *sound, int loop)
{
    if (sound != 0) {
        func_072BC8(moby, sound, 0, loop, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

void func_06FD50(Event *event, Moby *moby)
{
    Vec4 point;
    Contact contact;

    if (moby->cls->behavior->on_event != 0 && moby->cls->behavior->on_event(moby, event)) {
        return;
    }
    switch (event->type) {
    case 1:
        if (moby->cls->behavior->find_ground != 0 && moby->cls->behavior->find_ground(0, &point, &contact, moby)) {
            int is_step = event->flags & 2;
            int side = event->flags & 1;

            if (is_step) {
                GDE_Sound *sound = GetSound(event);

                if (sound != 0) {
                    SND_SetGlobalSoundRegister(1, D_001B5D34[contact.material].sound, 0);
                    SND_SetGlobalSoundRegister(2, side, 0);
                    PlaySound(moby, sound, 0);
                }
            }
        }
        break;
    case 0: {
        GDE_Sound *sound = GetSound(event);

        if (sound != 0) {
            if (SND_IsLooping(sound)) {
                if (!(moby->flags & 0x100000)) {
                    PlaySound(moby, event->sound, 1);
                    moby->flags |= 0x100000;
                }
            } else {
                PlaySound(moby, event->sound, 1);
            }
        }
        break;
    }
    case 3: {
        GDE_Sound *sound = GetSound(event);

        if (sound != 0) {
            SND_SetGlobalSoundRegister(3, func_054E68(), 0);
            PlaySound(moby, sound, 0);
        }
        break;
    }
    }
}
