/* USA LEVEL_01.REL, pinned / gnu-ee-trial, -O2 -G0.
 * 940/864 linked bytes, 231 differing words, first difference +0x0.
 * Reopening condition: Recover the table-search and flag-assembly region layout before revisiting the clock call offsets.
 */

/* Teleporter initializer. Resolve linked records before deciding whether
 * to activate the teleporter and register its bounds. */
typedef struct Teleporter Teleporter;
typedef struct TeleporterClass TeleporterClass;

typedef struct TeleporterPoint {
    float x;
    float y;
    float z;
} TeleporterPoint;

typedef struct TeleporterEntry {
    int class_id;
    char pad_04[8];
    int unlock_id;
} TeleporterEntry;

typedef struct TeleporterVariant {
    char pad_00[0xC];
    void *first;
    void *second;
    void *third;
    char pad_18[0x1C];
} TeleporterVariant;

struct TeleporterClass {
    char pad_00[4];
    TeleporterVariant *variants;
    char pad_08[0x37];
    unsigned char mode;
};

typedef struct TeleporterLinks {
    unsigned int primary;
    unsigned int secondary;
    unsigned int extra;
    int alternate_unlock;
    int fallback;
    unsigned char uses_clock;
    signed char unlock_index;
} TeleporterLinks;

typedef struct TeleporterState {
    unsigned short handle;
    unsigned char type;
    unsigned char pool;
    Teleporter *owner;
    const TeleporterEntry *entry;
} TeleporterState;

typedef struct TeleporterPool {
    char data[0x68];
} TeleporterPool;

struct Teleporter {
    char pad_00[0x40];
    TeleporterClass *cls;
    unsigned char variant;
    unsigned char phase;
    char pad_46[0xE];
    TeleporterLinks *links;
    TeleporterState *state;
    int class_id;
    char pad_60[4];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char visibility;
};

extern const TeleporterEntry D_00228098[];
extern char *D_00206D94;
extern int D_00208E50, D_00208E54;
extern float D_00208E58;
extern unsigned int D_001F3FB8, D_00208E5C;
extern TeleporterPool D_0022F6F8[];

extern int func_027408(int id, int mask);
extern unsigned char func_027680(unsigned int index);
extern unsigned char func_0276F0(unsigned int index);
extern int func_081D90(TeleporterPoint *low, TeleporterPoint *high, Teleporter *object);
extern void func_095270(TeleporterPool *pool, TeleporterState *state,
                       TeleporterPoint *low, TeleporterPoint *high, unsigned int flags);
extern void func_07CB58(Teleporter *object, float blend, unsigned int index);
extern void sceCdReadClock(void *rtc);
extern void sceScfGetLocalTimefromRTC(void *rtc);

int func_1B6FB8(Teleporter *object)
{
    TeleporterState *state = object->state;
    TeleporterLinks *links = object->links;
    const TeleporterEntry *entry = D_00228098;
    unsigned int i = 0;
    unsigned int flags;
    int has_primary = 0;
    TeleporterVariant *variant;
    TeleporterPoint low, high;

    state->entry = 0;
    if (entry->class_id == object->class_id) {
        state->entry = entry;
    } else {
        while (++i < 23) {
            entry = &D_00228098[i];
            if (entry->class_id == object->class_id) {
                state->entry = entry;
                break;
            }
        }
    }
    if (!state->entry)
        return 0;

    if (links->primary) {
        Teleporter *target = (Teleporter *)(D_00206D94 + links->primary);
        if (target->cls) {
            links->primary = (unsigned int)target;
            has_primary = 1;
        } else {
            links->primary = 0;
        }
    }
    if (!has_primary && links->fallback == -1)
        return 0;
    if (links->secondary) {
        Teleporter *target = (Teleporter *)(D_00206D94 + links->secondary);
        if (target->cls)
            links->secondary = (unsigned int)target;
        else
            links->secondary = 0;
    }

    if (object->phase == 0) {
        if (links->unlock_index != 0) {
            if (func_0276F0(links->unlock_index))
                object->phase = 1;
            else
                object->flags |= 0x20;
        } else if (links->alternate_unlock == 0) {
            if (func_027408(state->entry->unlock_id, 0xFF)) {
                object->phase = 1;
            } else {
                object->flags |= 0x20;
                if (links->extra)
                    links->extra = (unsigned int)(D_00206D94 + links->extra);
            }
        } else if (func_027680(links->alternate_unlock)) {
            object->phase = 1;
        } else {
            object->flags |= 0x20;
        }
    }
    if (links->uses_clock) {
        unsigned char time[8];
        unsigned int seconds;
        unsigned int minutes;
        unsigned int hours;
        float elapsed;

        sceCdReadClock(time);
        sceScfGetLocalTimefromRTC(time);
        seconds = time[1];
        minutes = time[2];
        hours = time[3];
        elapsed = (float)(seconds >> 4) * 10.0f + (float)(seconds & 0xF);
        D_00208E50 = (hours >> 4) * 10 + (hours & 0xF);
        D_00208E54 = (minutes >> 4) * 10 + (minutes & 0xF);
        D_00208E58 = elapsed;
        D_00208E5C = D_001F3FB8;
    }

    object->visibility = 60;
    state->handle = 0xFFFF;
    state->type = 2;
    state->owner = object;
    variant = &object->cls->variants[object->variant];
    flags = (object->flags & 0x1420) | 1;
    if (variant->first)
        flags |= 0x80;
    if (variant->second)
        flags |= 0x100;
    if (variant->third)
        flags |= 0x200;
    if (object->cls->mode == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;

    if (func_081D90(&low, &high, object)) {
        int pool = (high.x - low.x > 8.0f || high.z - low.z > 8.0f);
        state->pool = pool;
        func_095270(&D_0022F6F8[pool], state, &low, &high, flags);
    }
    func_07CB58(object, 0.0f, 1);
    return 1;
}
