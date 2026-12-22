/* RAC5 role
 * Symbol: func_17EE10
 * Name: UpdateHeart
 * Kind: descriptive
 * Subsystem: Level object / Clank heart
 * Confidence: medium
 * Behavior: Update of the Lvl09Heart object. Once the twelve debris slots of
 *   the linked debris object are empty it plays voice -46 and drops the link.
 *   In mode 0 it waits until the player point enters the trigger volume. In
 *   mode 1 a timer beats: each beat creates an effect of class 0x1247B4FF and
 *   alternates a pause of 10 with one of 0.14; the tint of a linked object
 *   pulses between 255 and 51. When the four pieces are in mode 4 it activates
 *   the door and the indicator and enters mode 2, otherwise it passes the
 *   value of D_0020C060 for the number of finished pieces to func_089468;
 *   other modes always use the last value.
 * Evidence: The class callback table names Lvl09Heart::update. func_0810E8
 *   tests a point against a volume and func_019740 returns the player point.
 *   The class records are searched by key in D_001F0890. The names door,
 *   indicator and pieces come from their use here; what func_089468 does with
 *   the value is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17EE10; one complete USA placement
 */

/* LEVEL_09.REL:0x17EE10 */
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
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

extern Registry *D_001F0890;
extern char D_0020BF98[];
extern char D_001F2498[];
extern float D_0020C060[4];

extern int func_0B0EE8(void *entry, int command, unsigned int scope);
extern char *func_019740(void);
extern int func_0810E8(Object *trigger, const char *position);
extern Object *func_078FF0(Entry *entry, int index, Object *object, int color);
extern void func_158FB8(Object *object);
extern void func_17DE38(Object *object);
extern void func_089468(void *effect, unsigned int mask, float value);

static inline Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001F0890->count; i++) {
        if (D_001F0890->entries[i].id == id)
            return &D_001F0890->entries[i];
    }
    return 0;
}

static inline void Spawn(unsigned int id, Object *object)
{
    Entry *entry = FindEntry(id);

    if (entry != 0)
        func_078FF0(entry, 0, object, 0xFF);
}

static inline int Blend(int from, int to, float t)
{
    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return to;
    return from + (int)((t * t * -2.0f * t + t * t * 3.0f) * (to - from));
}

static inline unsigned int Pulse(float phase)
{
    unsigned int color = 0;

    if (phase >= 0.0f)
        color = Blend(255, 51, phase);
    else if (phase >= -1.0f)
        color = Blend(255, 51, -phase);
    return color;
}

static inline unsigned int CountDebris(Object *debris)
{
    DebrisEntry *entry = debris->debris_entries;
    DebrisEntry *end = entry + 12;
    unsigned int count = 0;

    do {
        if (entry->object != 0)
            count++;
        entry++;
    } while (entry < end);
    return count;
}

void func_17EE10(Object *object)
{
    HeartLinks *links = object->links;

    if (links->debris != 0) {
        if (CountDebris(links->debris) == 0) {
            func_0B0EE8(D_0020BF98, -46, 0xFFFFFFFF);
            links->debris = 0;
        }
    }
    if (object->mode == 0) {
        if (func_0810E8(links->trigger, func_019740())) {
            object->fast = 0;
            object->mode = 1;
        }
    } else if (object->mode == 1) {
        unsigned int color;
        unsigned int count;
        unsigned int i;

        object->timer -= 1.0f / 30.0f;
        if (object->timer <= 1.0f / 30.0f) {
            Spawn(0x1247B4FF, object);
            if (!object->fast)
                object->timer = 0.14f;
            else
                object->timer = 10.0f;
            object->fast = !object->fast;
        } else if (object->timer <= 1.0f) {
            if (links->tint_phase <= -1.0f)
                links->tint_phase = 1.0f;
        }
        links->tint_phase -= 1.0f / 30.0f;
        color = Pulse(links->tint_phase);
        links->tint_target->tint = 0xFF000000 | (color << 16) | (color << 8) | color;
        count = 0;
        for (i = 0; i < 4; i++) {
            if (links->pieces[i]->mode == 4)
                count++;
        }
        if (count == 4) {
            func_158FB8(links->door);
            func_17DE38(links->indicator);
            object->mode = 2;
        } else {
            func_089468(D_001F2498, 0xFFFFFFFF, D_0020C060[count]);
        }
    } else {
        func_089468(D_001F2498, 0xFFFFFFFF, D_0020C060[3]);
    }
}
