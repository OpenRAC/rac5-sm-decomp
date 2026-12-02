/*
 * LEVEL_06.REL [0x19A900, 0x19AB5C).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 556 of 604 bytes with 143 differing words. First
 * difference +0x1C.
 * Reopen on link traversal and inlined vector-length scheduling before the three sqrtf
 * sites.
 */
typedef struct Actor Actor;
typedef struct Voice Voice;

typedef struct {
    float x, y, z;
    unsigned int reserved_0C;
} Vector;

typedef struct {
    unsigned int reserved_00;
    Vector axes[3];
} Path;

typedef union {
    unsigned int offset;
    Actor *actor;
    Path *path;
} Link;

typedef struct {
    Link parent;
    Link path;
    unsigned char reserved_08[0xC];
    Link targets[3];
    float lengths[3];
    unsigned char reserved_2C[8];
    Voice *voices[2];
    unsigned char initial_state;
} Settings;

struct Actor {
    unsigned char reserved_00[0x16];
    unsigned char type;
    unsigned char reserved_17[0x29];
    void *definition;
    unsigned char reserved_44;
    unsigned char state;
    unsigned char mode;
    unsigned char reserved_47[0xD];
    Settings *settings;
};

typedef struct {
    unsigned char reserved_00[0x14];
    float ratio[4];
} Sound;

extern unsigned char *D_001F5994;
extern Sound *D_001F7BD4;
extern Sound *D_001F7BD8;
extern float sqrtf(float);
extern void func_19AF20(Actor *, unsigned char);
extern void func_07A5B0(Actor *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);

static inline float length(const Vector *axis)
{
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;

    return sqrtf(x * x + y * y + z * z);
}

int func_19A900(Actor *actor)
{
    Settings *settings = actor->settings;
    Path *path;
    Sound *sound;
    unsigned int i;

    if (settings->parent.offset != 0) {
        settings->parent.actor = (Actor *)(D_001F5994 + settings->parent.offset);
        if (settings->parent.actor->type != 1)
            return 0;
    } else if (actor->state == 0) {
        return 0;
    }

    for (i = 0; i < 3; ++i) {
        Link *link = &settings->targets[i];
        if (link->offset != 0) {
            Actor *target = (Actor *)(D_001F5994 + link->offset);
            link->actor = target->definition != 0 ? target : 0;
        }
    }
    if (settings->path.offset == 0)
        return 0;
    settings->path.path = (Path *)(D_001F5994 + settings->path.offset);
    path = settings->path.path;
    settings->lengths[0] = length(&path->axes[0]);
    settings->lengths[1] = length(&path->axes[1]);
    settings->lengths[2] = length(&path->axes[2]);
    settings->initial_state = actor->state;
    func_19AF20(actor, actor->state);
    actor->mode = 0;

    sound = D_001F7BD4;
    if (sound != 0)
        func_07A5B0(actor, (int)sound, &settings->voices[0], 0, 0, 0, 0, 1,
                    sound->ratio[0], sound->ratio[1], sound->ratio[2], sound->ratio[3]);
    if (actor->state == 0) {
        sound = D_001F7BD8;
        if (sound != 0)
            func_07A5B0(actor, (int)sound, &settings->voices[1], 0, 0, 0, 0, 1,
                        sound->ratio[0], sound->ratio[1], sound->ratio[2], sound->ratio[3]);
    }
    return 1;
}
