/* RAC5 role
 * Symbol: func_0623B8
 * Name: Object_HandleSoundEvent
 * Kind: inferred
 * Subsystem: Animation / Sound events
 * Confidence: medium
 * Behavior: Handles one animation event of an object. The class may take the
 *   event itself through a hook. Event type 1 asks a class hook for the ground
 *   under the object, writes the surface material and the foot side to two
 *   global sound registers and plays the event's sound. Type 0 plays the
 *   event's sound once, using the object flag 0x100000 to start a looping
 *   sound only one time. Type 3 writes the value of func_054C10 to a third
 *   register before playing. The sound pointer of an event is looked up by key
 *   at first use. Returns nothing.
 * Evidence: SND_SetGlobalSoundRegister and SND_IsLooping are named imports,
 *   func_0EDE90 is the lookup of a sound by its key and func_065480 the object
 *   sound start used by many callers. The names footstep and foot side are
 *   inferred from the surface lookup and the single flag bit; the meaning of
 *   the class key 0x36919224 is not established here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0623B8, LEVEL_21.REL + 0x0623B8; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0623B8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct GDE_Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0x0C];
    unsigned int type;
    unsigned int flags;
    unsigned int key;
    Sound *sound;
} Event;

typedef struct {
    char pad00[0x0E];
    unsigned short surface;
    char pad10[0x10];
} Contact;

typedef struct {
    char pad00[0x0C];
    unsigned char material;
    char pad0D[3];
} Surface;

typedef struct Object Object;

typedef struct {
    char pad00[0x2C];
    int (*find_ground)(int mode, Vec4 *position, Contact *contact, Object *object);
    char pad30[0x14];
    int (*on_event)(Object *object, Event *event);
} Hooks;

typedef struct {
    char pad00[0x10];
    Hooks *hooks;
    char pad14[0x10];
    unsigned int key;
} Class;

struct Object {
    char pad00[0x40];
    Class *class_data;
    char pad44[0x20];
    unsigned int flags;
};

extern Surface *D_0015B724;
extern int D_0017D888;
extern void SND_SetGlobalSoundRegister__FUiScUi(unsigned int index, signed char value, unsigned int id);
extern int SND_IsLooping__FPC9GDE_Sound(const Sound *sound);
extern struct GDE_Sound *func_0EDE90(unsigned int key);
extern unsigned int func_054C10(void);
extern void func_065480(void *object, void *sound, int handle, int loop, int a4, int a5, int priority, int a7, float volume, float pitch, float near, float far);

static __inline__ Sound *GetSound(Event *event)
{
    if (!(event->flags & 0x80000000)) {
        event->sound = func_0EDE90(event->key);
        event->flags |= 0x80000000;
    }
    return event->sound;
}

static __inline__ void Play(Object *object, Sound *sound, int loop)
{
    if (sound != 0)
        func_065480(object, sound, 0, loop, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_0623B8(Event *event, Object *object)
{
    if (object->class_data->hooks->on_event != 0 && object->class_data->hooks->on_event(object, event))
        return;
    switch (event->type) {
    case 1:
        if (object->class_data->hooks->find_ground != 0) {
            Vec4 position;
            Contact contact;

            if (object->class_data->hooks->find_ground(0, &position, &contact, object)) {
                unsigned int foot = event->flags & 1;

                if (event->flags & 2) {
                    Sound *sound = GetSound(event);

                    if (sound != 0) {
                        unsigned char material = D_0015B724[contact.surface].material;

                        if (object->class_data->key == 0x36919224 && D_0017D888 != 0)
                            material |= 8;
                        SND_SetGlobalSoundRegister__FUiScUi(1, material, 0);
                        SND_SetGlobalSoundRegister__FUiScUi(2, foot, 0);
                        Play(object, sound, 0);
                    }
                }
            }
        }
        break;
    case 0:
        if (GetSound(event) != 0) {
            if (SND_IsLooping__FPC9GDE_Sound(event->sound)) {
                if (!(object->flags & 0x100000)) {
                    Play(object, event->sound, 1);
                    object->flags |= 0x100000;
                }
            } else {
                Play(object, event->sound, 1);
            }
        }
        break;
    case 3: {
        Sound *sound = GetSound(event);

        if (sound != 0) {
            SND_SetGlobalSoundRegister__FUiScUi(3, func_054C10(), 0);
            Play(object, sound, 0);
        }
        break;
    }
    }
}
