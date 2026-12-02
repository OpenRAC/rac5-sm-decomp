/*
 * LEVEL_06.REL [0x17E448, 0x17E6C4).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 588 of 636 bytes with 152 differing words. First
 * difference +0x4.
 * Reopen on parallel traversal of the three spawner arrays and on the class table
 * search.
 */
typedef struct Actor Actor;

typedef struct {
    int handler;
    unsigned int reserved_04;
    int rectangle;
    int mode;
    Actor *slots[8];
} Controller;

typedef struct {
    unsigned char reserved_00[0xC];
    int active;
} SpawnAsset;

typedef struct {
    unsigned int reserved_00;
    SpawnAsset *asset;
} SpawnSpec;

typedef struct {
    float time[6];
    SpawnSpec *specs[6];
    Actor *controller;
    float rate;
    unsigned char enabled[6];
} Settings;

struct Actor {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0xE];
    void *settings;
    unsigned char reserved_58[0x18];
    float time;
};

typedef struct {
    unsigned char reserved_00[0x24];
    unsigned int id;
    unsigned char reserved_28[0x1C];
} Class;

typedef struct {
    unsigned char reserved_00[0x34];
    Class *classes;
    unsigned int count;
} ClassTable;

extern ClassTable *D_001F5990;
extern void func_076268(Actor *, int);
extern Actor *func_076150(Class *, unsigned int, Actor *, unsigned int);
extern void func_1B02A8(Actor *, int, int, int, int, int);

static inline Class *find_class(ClassTable *table, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < table->count; ++i) {
        if (table->classes[i].id == id)
            return &table->classes[i];
    }
    return 0;
}

void func_17E448(Actor *actor)
{
    Settings *settings = actor->settings;
    unsigned int i;
    unsigned char state = settings->controller->state;

    if (actor->state == 0) {
        if (state == 2)
            actor->state = 1;
        return;
    }
    if (state == 6) {
        for (i = 0; i < 6; ++i)
            settings->enabled[i] = 1;
        actor->state = 0;
        actor->time = 0.0f;
        return;
    }
    if (state == 5) {
        func_076268(actor, 1);
        return;
    }

    actor->time += settings->rate * 0.033333335f;
    for (i = 0; i < 6; ++i) {
        Controller *controller;
        unsigned int slot;
        Class *cls;
        Actor *spawn;

        if (settings->specs[i] == 0 || !(settings->time[i] <= actor->time) ||
            settings->enabled[i] == 0)
            continue;

        controller = settings->controller->settings;
        for (slot = 0; slot < 8 && controller->slots[slot] != 0; ++slot)
            ;
        if (slot == 8) {
            settings->enabled[i] = 0;
            return;
        }
        cls = find_class(D_001F5990, 0x658B25EDu);
        if (cls != 0) {
            spawn = func_076150(cls, 0x34965B3Du, actor, 0xFF);
            if (spawn != 0) {
                SpawnSpec *spec = settings->specs[i];
                func_1B02A8(spawn, controller->rectangle, controller->handler,
                            controller->mode, (int)spec, spec->asset->active != 0);
                controller->slots[slot] = spawn;
            }
        }
        settings->enabled[i] = 0;
    }
}
