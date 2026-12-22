/* RAC5 role
 * Symbol: func_029290
 * Name: InitRecordManager
 * Kind: descriptive
 * Subsystem: Level data / Record setup
 * Confidence: medium
 * Behavior: Looks up the budget for the level setting, doubles it when
 *   func_026840 is true, and counts the records of the level that have child
 *   parts or a priority. It allocates the entries, links, slots, children and
 *   atoms for them, copies the shared settings and prepares the request and
 *   the child pool. For each used record it stores the transform, the link
 *   template, the priority, the sound and a child per part, then copies the
 *   atom fields of every record with their word offset, and stores the budget
 *   per atom.
 * Evidence: The records come from offset 0x24 of the level block D_001F5990,
 *   func_105D70 allocates each table with the file name D_001FBEC8 and the
 *   lines 500 to 504, func_029990 walks the same byte list and 72 byte blocks
 *   after it, and func_032DF0 initialises one child of 0xE4 bytes. What the
 *   records stand for in the game is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x029290; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x029290 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float field[6];
} Request;

typedef struct {
    unsigned char data[0xE4];
} Child;

typedef struct {
    unsigned char pad_00[0x58];
    Vec4 transform;
} Instance;

typedef struct {
    Vec3 position;
    float value;
    int pad_10[2];
} Part;

typedef struct {
    Part *parts;
    int count;
    Vec3 origin;
} GroupData;

typedef struct {
    int field_00;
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
    unsigned char pad_00[0x24];
    Record *records;
    int count;
} Level;

typedef struct {
    unsigned char pad_00[0x24];
    int count;
    unsigned char pad_28[0xB8];
    Vec4 transform;
} ContextTable;

typedef struct {
    unsigned char pad_00[0x1C];
    ContextTable *table;
} Context;

typedef struct Entry {
    int field_00;
    Vec4 position;
    float radius;
    unsigned char pad_18[0x10];
    unsigned char active;
    unsigned char pad_29[3];
    struct Entry *self;
} Entry;

typedef struct {
    unsigned char pad_00[0x10];
    unsigned char *active;
    Instance *instance;
    unsigned char pad_18[0x1C];
} Link;

typedef struct {
    unsigned int word[16];
} AtomFields;

typedef struct {
    int field_00;
    Link *links;
    int pad_08[6];
    int state;
    int pad_24[6];
    unsigned char slot_count;
    unsigned char pad_3D[3];
    int field_40;
} Settings;

typedef struct {
    AtomFields fields;
    Settings *settings;
    unsigned char slot;
    unsigned char field_45;
    unsigned short word_offset;
} Atom;

typedef struct {
    int first_child;
    int child_count;
    int priority;
    void *sound;
} Slot;

typedef struct {
    Slot *slots;
    int count;
    unsigned char indices[256];
    Atom *atoms;
    int atom_count;
    float weight;
    int field_114;
    int field_118;
    char pool[0x34];
    int field_150;
    int field_154;
} Manager;

typedef struct {
    int type;
    unsigned int sound;
} TypeSound;

extern Manager D_0021E4F0;
extern Level *D_001F5990;
extern int D_00209670;
extern int D_001FBEE0[];
extern char D_001FBEC8[];
extern char D_001FBF10[];
extern Link D_001FBF18;
extern Settings D_001E33B0;
extern Settings D_0021E648;
extern int D_001E33A4;
extern int D_001E33A8;
extern char D_0021E450[];
extern Vec3 D_00206CD8;

extern void func_0291B0(void);
extern int func_026840(void);
extern Context *func_07E108(unsigned int id);
extern int func_0290A8(Record *record);
extern TypeSound *func_029068(int type);
extern void *func_1206C0(unsigned int signature);
extern void *func_105D70(int size, int pool, const char *file, int line);
extern void func_030AE8(Request *request, unsigned int first, unsigned int second, int state);
extern void func_032DD0(char *context);
extern void func_033020(char *record, char *context, Child *children, int count, char *table);
extern void func_032DF0(Child *child, Request *request, Context *context, int index, Vec3 *to, Vec3 *from, float value);
extern void func_029170(void);
extern void func_029990(void);

static inline int Clamp(int value, int low, int high)
{
    int result = value >= high ? high : value;

    return result < low ? low : result;
}

static inline void PickBudget(void)
{
    if (D_001E33A4 == -1) {
        int budget = D_001FBEE0[Clamp(D_00209670, 0, 10)];

        if (func_026840())
            budget *= 2;
        D_001E33A4 = budget;
    }
}

static inline void SetPoint(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static inline void InitPool(char *record, char *context, Child *children, int count)
{
    func_032DD0(context);
    func_033020(record, context, children, count, D_001FBF10);
}

static inline void FillAtom(Atom *atom, AtomFields *fields, int slot, unsigned int offset)
{
    atom->fields = *fields;
    atom->settings = &D_001E33B0;
    atom->slot = slot;
    atom->word_offset = offset;
}

void func_029290(void)
{
    Request request;
    Record *records;
    int record_count;
    int atom_count;
    int count;
    int child_count;
    Entry *entries;
    Link *links;
    Child *children;
    Child *child;
    Atom *atom;

    D_001E33A8 = 1;
    func_0291B0();
    PickBudget();
    records = D_001F5990->records;
    record_count = D_001F5990->count;
    atom_count = 0;
    count = 0;
    child_count = 0;
    {
        int i;

        for (i = 0; i < record_count; i++) {
            Record *record = &records[i];
            int parts = 0;

            if (record->context_id != 0xFFFFFFFF)
                parts = func_07E108(record->context_id)->table->count;
            if (parts > 0 || func_0290A8(record) != -1) {
                child_count += parts;
                D_0021E4F0.indices[count++] = i;
                atom_count += record->atom_count;
            }
        }
    }
    entries = func_105D70(count * sizeof(Entry), 0, D_001FBEC8, 500);
    links = func_105D70(count * sizeof(Link), 0, D_001FBEC8, 501);
    D_0021E4F0.slots = func_105D70(count * sizeof(Slot), 0, D_001FBEC8, 502);
    children = func_105D70(child_count * sizeof(Child), 0, D_001FBEC8, 503);
    D_0021E4F0.atoms = func_105D70(atom_count * sizeof(Atom), 0, D_001FBEC8, 504);
    D_0021E4F0.count = count;
    D_0021E4F0.atom_count = atom_count;
    D_001E33B0.links = links;
    D_001E33B0.slot_count = count;
    D_0021E648 = D_001E33B0;
    D_0021E648.state = 0;
    func_030AE8(&request, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    InitPool(D_0021E4F0.pool, D_0021E450, children, child_count);
    child = children;
    {
        int i;

        for (i = 0; i < count; i++) {
            Record *record = &records[D_0021E4F0.indices[i]];
            Group *group = record->group;
            Vec4 transform;
            Entry *entry;
            Link *link;
            Slot *slot;
            Vec3 *origin;
            int parts;

            if (record->instance != 0)
                transform = record->instance->transform;
            else
                transform = func_07E108(record->context_id)->table->transform;
            entry = &entries[i];
            entry->field_00 = 0;
            SetPoint(&entry->position, &transform);
            entry->radius = transform.w;
            entry->active = 1;
            entry->self = entry;
            link = &links[i];
            *link = D_001FBF18;
            link->instance = record->instance;
            if (record->instance != 0)
                link->active = 0;
            else
                link->active = &entry->active;
            origin = &D_00206CD8;
            parts = 0;
            if (group != 0 && group->data != 0) {
                parts = group->data->count;
                origin = &group->data->origin;
            }
            slot = &D_0021E4F0.slots[i];
            slot->child_count = parts;
            slot->first_child = child - children;
            slot->priority = func_0290A8(record);
            slot->sound = func_1206C0(func_029068(record->type)->sound);
            if (parts > 0) {
                Context *context = func_07E108(record->context_id);
                int j;

                for (j = 0; j < parts; j++) {
                    Part *part = &group->data->parts[j];

                    func_032DF0(child, &request, context, j, &part->position, origin, part->value);
                    child++;
                }
            }
        }
    }
    atom = D_0021E4F0.atoms;
    {
        int i;

        for (i = 0; i < count; i++) {
            Record *record = &records[D_0021E4F0.indices[i]];
            unsigned char *source = record->atoms;
            int atoms = record->atom_count;
            int j;

            for (j = 0; j < atoms; j++) {
                FillAtom(atom, (AtomFields *)source, i, (unsigned int)(source - record->atoms) >> 2);
                atom++;
                source += 0x64 + source[0x62] * 8;
            }
        }
    }
    D_0021E4F0.weight = atom_count != 0 ? (float)D_001E33A4 / (float)atom_count : 0.0f;
    func_029170();
    func_029990();
}
