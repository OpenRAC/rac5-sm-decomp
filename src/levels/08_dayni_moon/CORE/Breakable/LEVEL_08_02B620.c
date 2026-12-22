/* RAC5 role
 * Symbol: func_02B620
 * Name: InitRecordManager
 * Kind: descriptive
 * Subsystem: Level data / Record setup
 * Confidence: medium
 * Behavior: Looks up the budget for the level setting, doubles it when
 *   func_0288B8 is true, and counts the records of the level that have child
 *   parts or a priority. It allocates the entries, links, slots, children and
 *   atoms for them, copies the shared settings and prepares the request and
 *   the child pool. For each used record it stores the transform, the link
 *   template, the priority, the sound and a child per part, then copies the
 *   atom fields of every record with their word offset, and stores the budget
 *   per atom.
 * Evidence: The records come from offset 0x24 of the level block D_0024FC50,
 *   func_11FF40 allocates each table with the file name D_00256CC8 and the
 *   lines 500 to 504, func_02BD20 walks the same byte list and 72 byte blocks
 *   after it, and func_03B218 initialises one child of 0xE4 bytes. What the
 *   records stand for in the game is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x02B620; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x02B620 */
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

extern Manager D_002809F0;
extern Level *D_0024FC50;
extern int D_00264470;
extern int D_00256CE0[];
extern char D_00256CC8[];
extern char D_00256D10[];
extern Link D_00256D18;
extern Settings D_0023D030;
extern Settings D_00280B48;
extern int D_0023D024;
extern int D_0023D028;
extern char D_00280950[];
extern Vec3 D_00261AD8;

extern void func_02B540(void);
extern int func_0288B8(void);
extern Context *func_08D2E0(unsigned int id);
extern int func_02B438(Record *record);
extern TypeSound *func_02B3F8(int type);
extern void *func_13B5A0(unsigned int signature);
extern void *func_11FF40(int size, int pool, const char *file, int line);
extern void func_038958(Request *request, unsigned int first, unsigned int second, int state);
extern void func_03B1F8(char *context);
extern void func_03B448(char *record, char *context, Child *children, int count, char *table);
extern void func_03B218(Child *child, Request *request, Context *context, int index, Vec3 *to, Vec3 *from, float value);
extern void func_02B500(void);
extern void func_02BD20(void);

static inline int Clamp(int value, int low, int high)
{
    int result = value >= high ? high : value;

    return result < low ? low : result;
}

static inline void PickBudget(void)
{
    if (D_0023D024 == -1) {
        int budget = D_00256CE0[Clamp(D_00264470, 0, 10)];

        if (func_0288B8())
            budget *= 2;
        D_0023D024 = budget;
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
    func_03B1F8(context);
    func_03B448(record, context, children, count, D_00256D10);
}

static inline void FillAtom(Atom *atom, AtomFields *fields, int slot, unsigned int offset)
{
    atom->fields = *fields;
    atom->settings = &D_0023D030;
    atom->slot = slot;
    atom->word_offset = offset;
}

void func_02B620(void)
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

    D_0023D028 = 1;
    func_02B540();
    PickBudget();
    records = D_0024FC50->records;
    record_count = D_0024FC50->count;
    atom_count = 0;
    count = 0;
    child_count = 0;
    {
        int i;

        for (i = 0; i < record_count; i++) {
            Record *record = &records[i];
            int parts = 0;

            if (record->context_id != 0xFFFFFFFF)
                parts = func_08D2E0(record->context_id)->table->count;
            if (parts > 0 || func_02B438(record) != -1) {
                child_count += parts;
                D_002809F0.indices[count++] = i;
                atom_count += record->atom_count;
            }
        }
    }
    entries = func_11FF40(count * sizeof(Entry), 0, D_00256CC8, 500);
    links = func_11FF40(count * sizeof(Link), 0, D_00256CC8, 501);
    D_002809F0.slots = func_11FF40(count * sizeof(Slot), 0, D_00256CC8, 502);
    children = func_11FF40(child_count * sizeof(Child), 0, D_00256CC8, 503);
    D_002809F0.atoms = func_11FF40(atom_count * sizeof(Atom), 0, D_00256CC8, 504);
    D_002809F0.count = count;
    D_002809F0.atom_count = atom_count;
    D_0023D030.links = links;
    D_0023D030.slot_count = count;
    D_00280B48 = D_0023D030;
    D_00280B48.state = 0;
    func_038958(&request, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    InitPool(D_002809F0.pool, D_00280950, children, child_count);
    child = children;
    {
        int i;

        for (i = 0; i < count; i++) {
            Record *record = &records[D_002809F0.indices[i]];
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
                transform = func_08D2E0(record->context_id)->table->transform;
            entry = &entries[i];
            entry->field_00 = 0;
            SetPoint(&entry->position, &transform);
            entry->radius = transform.w;
            entry->active = 1;
            entry->self = entry;
            link = &links[i];
            *link = D_00256D18;
            link->instance = record->instance;
            if (record->instance != 0)
                link->active = 0;
            else
                link->active = &entry->active;
            origin = &D_00261AD8;
            parts = 0;
            if (group != 0 && group->data != 0) {
                parts = group->data->count;
                origin = &group->data->origin;
            }
            slot = &D_002809F0.slots[i];
            slot->child_count = parts;
            slot->first_child = child - children;
            slot->priority = func_02B438(record);
            slot->sound = func_13B5A0(func_02B3F8(record->type)->sound);
            if (parts > 0) {
                Context *context = func_08D2E0(record->context_id);
                int j;

                for (j = 0; j < parts; j++) {
                    Part *part = &group->data->parts[j];

                    func_03B218(child, &request, context, j, &part->position, origin, part->value);
                    child++;
                }
            }
        }
    }
    atom = D_002809F0.atoms;
    {
        int i;

        for (i = 0; i < count; i++) {
            Record *record = &records[D_002809F0.indices[i]];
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
    D_002809F0.weight = atom_count != 0 ? (float)D_0023D024 / (float)atom_count : 0.0f;
    func_02B500();
    func_02BD20();
}
