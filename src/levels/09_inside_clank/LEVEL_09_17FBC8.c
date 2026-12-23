/* RAC5 role
 * Symbol: func_17FBC8
 * Name: CarriedObjectEvent
 * Kind: descriptive
 * Subsystem: Inside Clank / Carried object
 * Confidence: medium
 * Behavior: Handles the events of an object that can be carried. Event 0
 *   unlinks its node, event 2 stops its sound and ends the carrying. Any other
 *   event starts the carrying in state 0 with a sound, or completes it with
 *   event 1 when the object found nearby is the wanted one; both save the
 *   current transform. Returns 1 only when it is completed.
 * Evidence: An accepted setup function of the object registers this function
 *   as an event callback. func_07D450 starts a sound, func_07D5B8 stops one,
 *   func_17FA70 returns the object that is compared with the reference, and
 *   the accepted update of the object blends its pose from the saved transform
 *   D_0037E298. The names of the events are inferred.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17FBC8; one complete USA placement
 */

/* LEVEL_09.REL:0x17FBC8 */
typedef struct Object Object;
typedef struct Voice Voice;
typedef struct Link Link;

struct Link {
    Link *next;
    char pad_04[0x10];
    Link **previous_link;
};

typedef struct {
    char pad_00[0x20];
    int active;
    Link link;
    Voice *voice;
} Node;

typedef struct {
    Object *reference;
} Info;

struct Object {
    float transform[16];
    char pad_40[5];
    unsigned char state;
    char pad_46[0xE];
    Info *info;
    Node *node;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    unsigned int field_70;
};

typedef struct {
    char pad_00[0x14];
    float ratio_14;
    float ratio_18;
    float ratio_1C;
    float ratio_20;
} SoundConfig;

extern SoundConfig *D_001F24D0;
extern float D_0037E298[16];
extern void func_07D5B8(char *record);
extern void func_07D450(Object *object, SoundConfig *sound, Voice **handle, int loop,
                       int c4, int b1, unsigned char priority, int b0,
                       float f0, float f1, float f2, float f3);
extern Object *func_17FA70(Object *object);

static __inline__ void save_transform(Object *object)
{
    D_0037E298[8] = object->transform[8];
    D_0037E298[9] = object->transform[9];
    D_0037E298[10] = object->transform[10];
    D_0037E298[11] = object->transform[11];
    D_0037E298[0] = object->transform[0];
    D_0037E298[1] = object->transform[1];
    D_0037E298[2] = object->transform[2];
    D_0037E298[3] = object->transform[3];
    D_0037E298[4] = object->transform[4];
    D_0037E298[5] = object->transform[5];
    D_0037E298[6] = object->transform[6];
    D_0037E298[7] = object->transform[7];
    D_0037E298[12] = object->transform[12];
    D_0037E298[13] = object->transform[13];
    D_0037E298[14] = object->transform[14];
    D_0037E298[15] = object->transform[15];
}

static __inline__ void Unlink(Link *link)
{
    if (link->previous_link) {
        *link->previous_link = link->next;
        if (link->next)
            link->next->previous_link = link->previous_link;
        link->previous_link = 0;
    }
}

static __inline__ void Play(Object *object, SoundConfig *sound, Voice **voice)
{
    if (sound)
        func_07D450(object, sound, voice, 0, 0, 0, 0, 1, sound->ratio_14, sound->ratio_18, sound->ratio_1C, sound->ratio_20);
}

int func_17FBC8(Object *object, Object *other, int event)
{
    Info *info = object->info;
    Node *node = object->node;

    if (event == 0) {
        Unlink(&node->link);
    } else if (event == 2) {
        if (object->state >= 2 && object->state <= 4)
            return 0;
        if (node->voice) {
            func_07D5B8((char *)node->voice);
            node->voice = 0;
        }
        object->state = 3;
        node->active = 0;
        object->flags &= ~0x400;
    } else if (object->state == 0) {
        Play(object, D_001F24D0, &node->voice);
        object->field_70 = 0;
        object->flags |= 0x400;
        save_transform(object);
        object->state = 1;
        return 0;
    } else if (func_17FA70(object) == info->reference && event == 1 && object->state != 2) {
        object->field_70 = 0;
        save_transform(object);
        object->state = 2;
        object->flags |= 0x400;
        return 1;
    }
    return 0;
}
