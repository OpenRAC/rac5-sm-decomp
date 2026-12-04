/* USA LEVEL_01.REL:0x02AEA8, 1788 retail bytes.
 * Pinned GNU EE emits 1788 bytes with 360 differing words starting at 0xC.
 * Confirm the child request layout and the alignment of the settings copy before
 * retrying the initialization and arena allocation order.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char payload[0x18];
} Request;

typedef struct {
    unsigned char payload[0xE4];
} Child;

typedef struct {
    unsigned char pad[0x58];
    Vec4 transform;
} Instance;

typedef struct {
    Vec3 position;
    float value;
    unsigned char pad10[8];
} Part;

typedef struct {
    Part *parts;
    int count;
    Vec3 position;
} GroupData;

typedef struct {
    unsigned char pad00[4];
    GroupData *data;
} Group;

typedef struct {
    int type;
    unsigned int context_id;
    Instance *instance;
    Group *group;
    unsigned char *atoms;
    int atom_count;
} Record;

typedef struct {
    unsigned char pad00[0x24];
    Record *records;
    int count;
} Level;

typedef struct {
    unsigned char pad00[0x24];
    int count;
    unsigned char pad28[0xB8];
    Vec4 transform;
} ContextTable;

typedef struct {
    unsigned char pad00[0x1C];
    ContextTable *table;
} Context;

typedef struct Entry Entry;

struct Entry {
    int word;
    Vec4 position;
    float extra;
    unsigned char pad18[0x10];
    unsigned char active;
    unsigned char pad29[3];
    Entry *self;
};

typedef struct {
    unsigned char pad00[0x10];
    unsigned char *active;
    Instance *instance;
    unsigned char pad18[0x1C];
} Link;

typedef struct {
    unsigned int value[16];
} AtomFields;

typedef struct {
    unsigned int word;
    Link *links;
    unsigned char pad08[0x18];
    unsigned int state;
    unsigned char pad24[0x18];
    unsigned char slot_count;
    unsigned char pad3D[7];
} Settings;

typedef struct {
    AtomFields fields;
    Settings *settings;
    unsigned char slot;
    unsigned char pad45;
    unsigned short word_offset;
} Atom;

typedef struct {
    int first_child;
    int child_count;
    int variant;
    int handle;
} Slot;

typedef struct {
    Slot *slots;
    int count;
    unsigned char indices[256];
    Atom *atoms;
    int atom_count;
    float weight;
} State;

extern State D_00231770;
extern Level *D_00206D90;
extern int D_0021A7F0;
extern unsigned int D_0020D060[];
extern const char D_0020D048[];
extern unsigned int D_0020D090;
extern Link D_0020D098;
extern Settings D_001F44B0, D_002318C8;
extern int D_001F44A4, D_001F44A8;
extern unsigned char D_002316D0[], D_0023188C[];
extern const Vec3 D_00217E58;

extern void func_02ADC8(void);
extern int func_028290(void);
extern Context *func_085290(unsigned int id);
extern int func_02ACC0(Record *record);
extern const int *func_02AC80(int type);
extern int func_12A068(int key);
extern void *func_10F7A0(int size, int heap, const char *file, int line);
extern void func_034098(Request *request, unsigned int a, unsigned int b, int c);
extern void func_036380(char *item);
extern void func_0365D0(char *record, void *context, unsigned int storage,
                       unsigned int count, unsigned int descriptor);
extern void func_0363A0(Child *child, Request *request, Context *context, int index,
                       Vec3 *to, const Vec3 *from, float value);
extern void func_02AD88(void);
extern void func_02B5A8(void);

void func_02AEA8(void)
{
    int i, j;
    int count = 0;
    int child_count = 0;
    int atom_count = 0;
    Record *records;
    int record_count;
    Entry *entries;
    Link *links;
    Child *children, *child;
    Atom *atom;
    Request request;

    D_001F44A8 = 1;
    func_02ADC8();
    if (D_001F44A4 == -1) {
        int limit = D_0021A7F0 < 10 ? D_0021A7F0 : 10;
        unsigned int value = D_0020D060[limit < 0 ? 0 : limit];
        if (func_028290())
            value *= 2;
        D_001F44A4 = value;
    }

    record_count = D_00206D90->count;
    records = D_00206D90->records;
    for (i = 0; i < record_count; ++i) {
        Record *record = &records[i];
        int children = 0;

        if (record->context_id != (unsigned int)-1)
            children = func_085290(record->context_id)->table->count;
        if (children > 0 || func_02ACC0(record) != -1) {
            child_count += children;
            D_00231770.indices[count++] = i;
            atom_count += record->atom_count;
        }
    }

    entries = func_10F7A0(count * sizeof *entries, 0, D_0020D048, 500);
    links = func_10F7A0(count * sizeof *links, 0, D_0020D048, 501);
    D_00231770.slots = func_10F7A0(count * sizeof *D_00231770.slots, 0, D_0020D048, 502);
    children = func_10F7A0(child_count * sizeof *children, 0, D_0020D048, 503);
    child = children;
    D_00231770.atoms = func_10F7A0(atom_count * sizeof *D_00231770.atoms, 0, D_0020D048, 504);
    D_00231770.count = count;
    D_00231770.atom_count = atom_count;
    D_001F44B0.slot_count = count;
    D_001F44B0.links = links;
    D_002318C8 = D_001F44B0;
    D_002318C8.state = 0;
    func_034098(&request, (unsigned int)-1, (unsigned int)-1, 1);
    func_036380((char *)D_002316D0);
    func_0365D0((char *)D_0023188C, D_002316D0, (unsigned int)children,
                child_count, (unsigned int)&D_0020D090);

    for (i = 0; i < count; ++i) {
        Record *record = &records[D_00231770.indices[i]];
        Entry *entry = &entries[i];
        Link *link = &links[i];
        Group *group = record->group;
        Slot *slot;
        Vec4 transform;
        const Vec3 *origin = &D_00217E58;
        int parts = 0;

        if (record->instance)
            transform = record->instance->transform;
        else
            transform = func_085290(record->context_id)->table->transform;
        entry->word = 0;
        entry->position.x = transform.x;
        entry->position.y = transform.y;
        entry->position.z = transform.z;
        entry->position.w = 1.0f;
        entry->extra = transform.w;
        entry->active = 1;
        entry->self = entry;

        *link = D_0020D098;
        link->instance = record->instance;
        link->active = record->instance ? 0 : &entry->active;

        if (group && group->data) {
            parts = group->data->count;
            origin = &group->data->position;
        }
        slot = &D_00231770.slots[i];
        slot->child_count = parts;
        slot->first_child = child - children;
        slot->variant = func_02ACC0(record);
        slot->handle = func_12A068(func_02AC80(record->type)[1]);
        if (parts > 0) {
            Context *context = func_085290(record->context_id);

            for (j = 0; j < parts; ++j) {
                Part *part = &group->data->parts[j];

                func_0363A0(child, &request, context, j, &part->position, origin,
                            part->value);
                ++child;
            }
        }
    }

    atom = D_00231770.atoms;
    for (i = 0; i < count; ++i) {
        Record *record = &records[D_00231770.indices[i]];
        unsigned char *source = record->atoms;

        for (j = 0; j < record->atom_count; ++j) {
            atom->fields = *(const AtomFields *)source;
            atom->settings = &D_001F44B0;
            atom->slot = i;
            atom->word_offset = (unsigned int)(source - record->atoms) >> 2;
            ++atom;
            source += 0x64 + source[0x62] * 8;
        }
    }

    D_00231770.weight = atom_count ? (float)D_001F44A4 / (float)atom_count : 0.0f;
    func_02AD88();
    func_02B5A8();
}
