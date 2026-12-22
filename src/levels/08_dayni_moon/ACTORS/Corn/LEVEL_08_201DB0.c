/* RAC5 role
 * Symbol: func_201DB0
 * Name: LoadSharedCornModels
 * Kind: inferred
 * Subsystem: Level setup / Corn
 * Confidence: medium
 * Behavior: Finds the asset entry with id 0xC9130C02 in the table at
 *   D_0024FC50 and walks its models: one gets a 12 byte animation resource,
 *   one a shared model record, and every other model fills the next record of
 *   D_003EADC0 with its descriptor and scale. It then prepares the shared
 *   animation object, two animation pools and their pair record, clears
 *   D_003EB17C and starts a particle group. Nothing is returned.
 * Evidence: The allocation passes the file name ACTORS/Corn.cpp to
 *   func_11FF40 (MEM_malloc); func_20F710 and func_20FAB0 belong to the
 *   lightweight animation code and func_09F4F0 is a particle group call.
 *   Called once from LEVEL_08:0x16EFC0 during level start. The original name
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x201DB0; one complete USA placement
 */

/* LEVEL_08.REL:0x201DB0 */
typedef struct {
    unsigned char pad_00[4];
    int model;
    unsigned char pad_08[0x18];
    unsigned int id;
    unsigned char pad_24[0x10];
} ModelEntry;

typedef struct {
    unsigned char pad_00[4];
    ModelEntry *models;
    unsigned char pad_08[0x1C];
    unsigned int id;
    unsigned char pad_28[0x14];
    unsigned char model_count;
    unsigned char pad_3D[7];
} Entry;

typedef struct {
    unsigned char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    unsigned char pad_00[0xE4];
    float scale;
    unsigned char pad_E8[4];
    const void *descriptor;
} ModelSlot;

typedef struct {
    float value;
    unsigned char pad_04[0x38];
} ModelScale;

typedef struct {
    unsigned int index;
    float scale;
    unsigned char pad_08[8];
} PoolSlot;

typedef struct {
    unsigned char bytes[0x20];
} AnimPool;

extern Table *D_0024FC50;
extern ModelSlot D_003EADC0[];
extern const ModelScale D_00278554[];
extern const PoolSlot D_00278728[];
extern AnimPool D_003EAFA0[2];
extern char D_003EAFE0[], D_003EB090[], D_00278510[], D_00278700[];
extern unsigned char D_003EB140[], D_003EB180[], D_003EB1A8[], D_003EB1C0[];
extern char D_00278748[], D_00278770[];
extern int D_003EB17C, D_003EB1A0[];
extern unsigned int D_002E7040[];

extern void func_038978(void *output, int model, unsigned int mask);
extern void *func_11FF40(unsigned int size, int category, char *file, unsigned int line);
extern void func_20F710(char *output, char *entry);
extern void func_203470(unsigned char *output, ModelEntry *entry);
extern void func_038958(void *output, unsigned int a, unsigned int b, int flags);
extern void func_038940(void *output);
extern void func_0AA418(void *link, int descriptor);
extern void func_202F28(void *output, int kind, int id, void *record);
extern void func_20FAB0(AnimPool *pool, char ***resource, const PoolSlot *slot, unsigned int count);
extern void func_20FBE8(int *output, int first, int count);
extern int func_115670(unsigned int flags);
extern int func_09F4F0(void *group, int index, int mode);

static inline Entry *find_entry(Table *table, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        Entry *entry = &table->entries[i];

        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}

void func_201DB0(void)
{
    char *resource = 0;
    Entry *entry = find_entry(D_0024FC50, 0xC9130C02u);
    ModelEntry *model;
    ModelEntry *end;
    int n = 0;
    int i;
    int particle;

    end = entry->models + entry->model_count;
    for (model = entry->models; model != end; model++) {
        if (model->id == 0xC9130C02u) {
            func_038978(D_003EAFE0, model->model, 0xFFFF);
            resource = func_11FF40(12, 0, D_00278510, 419);
            func_20F710(resource, (char *)model);
        } else if (model->id == 0x2FA0E05Eu) {
            func_038978(D_003EB090, model->model, 0xFFFF);
        } else {
            ModelSlot *slot = &D_003EADC0[n];

            func_203470((unsigned char *)slot, model);
            slot->descriptor = D_00278700;
            slot->scale = D_00278554[n].value;
            n++;
        }
    }

    func_038958(D_003EB1A8, 0xFFFFFFFFu, 0xFFFFFFFFu, 0);
    func_038940(D_003EB1A8);
    func_0AA418(D_003EB140, (int)D_00278748);
    func_202F28(D_003EB140 + 0x1C, (int)D_003EAFE0, (int)resource, D_003EB1A8);

    for (i = 0; i < 2; i++) {
        const PoolSlot *ps = &D_00278728[i];
        func_20FAB0(&D_003EAFA0[i], (char ***)resource, ps, 2);
    }
    func_20FBE8(D_003EB1A0, (int)D_003EAFA0, 2);

    D_003EB17C = 0;
    func_0AA418(D_003EB180, (int)D_00278770);
    particle = func_115670((D_002E7040[0x104 / 4] << 16) | 0x5800B0C1u);
    func_09F4F0(D_003EB1C0, particle, 0);
}
