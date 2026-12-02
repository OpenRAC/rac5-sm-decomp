/* USA LEVEL_09.REL at 0x17EE10. gnu-ee-trial linked 868/916 bytes.
 * 204 differing words. First difference at +0x1C.
 * Compare the counted resource lookup and signed tint bands with the preceding Heart initializer.
 */

typedef struct Object Object;
typedef struct {
    Object *object;
    char pad04[0x18];
} DebrisEntry;
typedef struct {
    Object *pieces[4];
    Object *link10;
    Object *indicator;
    Object *trigger;
    Object *door;
    Object *debris;
    Object *tint_target;
    float tint_phase;
} HeartLinks;
struct Object {
    char pad00[0x45];
    unsigned char mode;
    unsigned char fast;
    char pad47[0xD];
    HeartLinks *links;
    DebrisEntry *debris_entries;
    unsigned int tint;
    char pad60[0x10];
    float timer;
};

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Resource;
typedef struct {
    char pad00[0x34];
    Resource *resources;
    unsigned int count;
} ResourceTable;

extern ResourceTable *D_001F0890;
extern char D_0020BF98[];
extern char D_001F2498[];
extern float D_0020C060[4];
extern void func_0B0EE8(void *entry, void *command, void *scope);
extern char *func_019740(void);
extern int func_0810E8(Object *trigger, const char *position);
extern void func_078FF0(Resource *resource, int index, Object *object, int color);
extern void func_158FB8(Object *object);
extern void func_17DE38(Object *object);
extern void func_089468(void *effect, int mask, float value);

static __inline__ Resource *FindResource(ResourceTable *table, unsigned int id)
{
    Resource *entry = table->resources;
    unsigned int i;

    for (i = 0; i < table->count; ++i, ++entry) {
        if (entry->id == id)
            return entry;
    }
    return 0;
}

static __inline__ int Tint(float phase)
{
    int color = 0;
    if (phase >= 0.0f) {
        if (phase <= 0.0001f)
            return 255;
        if (phase >= 0.999f)
            return 51;
    } else if (phase >= -1.0f) {
        phase = -phase;
        if (phase <= 0.0001f)
            return 255;
        if (phase >= 0.999f)
            return 51;
    } else {
        return color;
    }

    {
        float square = phase * phase;
        return 255 + (int)(((square * -2.0f) * phase + square * 3.0f) * -204.0f);
    }
}

void func_17EE10(Object *object)
{
    HeartLinks *links = object->links;
    unsigned int i;
    unsigned int count;
    unsigned int color;

    if (links->debris != 0) {
        DebrisEntry *entry = links->debris->debris_entries;
        DebrisEntry *end = entry + 12;
        count = 0;
        do {
            if (entry->object != 0)
                ++count;
            ++entry;
        } while (entry < end);
        if (count == 0) {
            func_0B0EE8(D_0020BF98, (void *)-46, (void *)-1);
            links->debris = 0;
        }
    }

    if (object->mode == 0) {
        const char *pos = func_019740();
        if (func_0810E8(links->trigger, pos)) {
            object->fast = 0;
            object->mode = 1;
        }
    } else if (object->mode == 1) {
        object->timer -= 1.0f / 30.0f;
        if (object->timer <= 1.0f / 30.0f) {
            Resource *resource = FindResource(D_001F0890, 0x1247B4FFu);
            if (resource != 0)
                func_078FF0(resource, 0, object, 0xFF);
            if (object->fast != 0)
                object->timer = 10.0f;
            else
                object->timer = 0.14f;
            object->fast = object->fast == 0;
        } else if (object->timer <= 1.0f && links->tint_phase <= -1.0f) {
            links->tint_phase = 1.0f;
        }

        links->tint_phase -= 1.0f / 30.0f;
        color = Tint(links->tint_phase);
        links->tint_target->tint = 0xFF000000u | (color << 16) | (color << 8) | color;

        count = 0;
        for (i = 0; i < 4; ++i) {
            if (links->pieces[i]->mode == 4)
                ++count;
        }
        if (count == 4) {
            func_158FB8(links->door);
            func_17DE38(links->indicator);
            object->mode = 2;
        } else {
            func_089468(D_001F2498, -1, D_0020C060[count]);
        }
    } else {
        func_089468(D_001F2498, -1, D_0020C060[3]);
    }
}
