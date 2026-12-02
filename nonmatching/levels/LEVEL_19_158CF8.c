/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_19.REL:158CF8 452/484 B, 117 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Check the timer address selection and template-entry pointer lifetime against retail.
 */

typedef struct Object Object;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float volume, pitch, minRange, maxRange;
} Sound;

typedef struct {
    Object *linked;
    char pad04[8];
    Voice *voice;
    float timer;
} State;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Template;

typedef struct {
    char pad00[0x34];
    Template *entries;
    unsigned int count;
} TemplateTable;

struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern Sound *D_001BEFD0;
extern unsigned int D_001BEFD4;
extern TemplateTable *D_001B5A20;
extern char D_001CDE80[];

extern unsigned int func_1135E0(void);
extern void func_0A5058(unsigned char, float);
extern void func_115BB0(int, int, int, int);
extern void func_073660(Object *, int, Voice **, int, int, int, unsigned char, int,
                       float, float, float, float);
extern Object *func_06F898(Template *, unsigned int, char *, int);
extern void func_159030(Object *);
extern void func_1591D0(Object *);
extern void func_159670(Object *);

static __inline__ Template *findTemplate(TemplateTable *table, unsigned int key)
{
    unsigned int i, count = table->count;
    Template *entry;

    if (count == 0)
        return 0;
    entry = table->entries;
    for (i = 0; i < count; ++i, ++entry) {
        if (entry->key == key)
            return entry;
    }
    return 0;
}

void func_158CF8(Object *object, float step)
{
    State *state = object->state;
    float zero = 0.0f;
    float *time;
    Sound *sound;

    state->timer -= step;
    time = state->timer > zero ? &state->timer : &zero;
    state->timer = *time;

    if (func_1135E0()) {
        func_0A5058(0x1E, state->timer);
        if (state->timer <= zero) {
            func_115BB0(1, 0, 0x5A, 1);
            return;
        }
    }

    if (state->linked && (state->linked->flags & 6))
        state->linked = 0;

    if (object->mode != 4 && state->linked == 0) {
        if (state->voice == 0 && (sound = D_001BEFD0) != 0) {
            func_073660(object, (int)sound, &state->voice, 0, 0, 0, 0, 1,
                        sound->volume, sound->pitch, sound->minRange, sound->maxRange);
        }
        if (++D_001BEFD4 >= 4) {
            Template *entry = findTemplate(D_001B5A20, 0x0EC2F48Fu);
            state->linked = entry ? func_06F898(entry, 0x0EC2F48Fu, D_001CDE80, 0xFF) : 0;
        }
    }
    func_159030(object);
    func_1591D0(object);
    func_159670(object);
}
