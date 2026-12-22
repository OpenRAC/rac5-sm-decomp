/* RAC5 role
 * Symbol: func_0FA1B0
 * Name: BuildPathObjects
 * Kind: descriptive
 * Subsystem: World / Path objects
 * Confidence: medium
 * Behavior: Finds the asset with one fixed identifier in the asset table and
 *   builds its run-time records. It marks the models used by the enabled
 *   placements that have a path, allocates one shape record per used model and
 *   one record per model part, and fills them. It then allocates one object
 *   per enabled placement, seeds and places it on its path, and numbers the
 *   objects that got a finite distance. The counts and arrays are stored in
 *   the world record; nothing is built when the asset or its placements are
 *   missing.
 * Evidence: func_0D4FE0 is the allocator with file name and line,
 *   func_0F9B38 fills a shape record from a model, func_11D540 sets up a part
 *   and func_0F9EA8 registers an object on a path. rand supplies the seed for
 *   func_133E90 and func_0F9E38 is stored as the object callback. The kind of
 *   vehicle or creature behind the asset identifier is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FA1B0, LEVEL_21.REL + 0x0FA1B0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FA1B0 */
/* One-byte boolean, as the bool of the original C++ code. */
typedef enum Bool { FALSE, TRUE } __attribute__((packed)) Bool;

typedef struct Part {
    char pad00[0x18];
} Part;

typedef struct PartList {
    Part *parts;
    int count;
} PartList;

typedef struct Skeleton {
    char pad00[4];
    PartList *list;
} Skeleton;

typedef struct Model {
    char pad00[4];
    void *materials;
    char pad08[0xC];
    int *source;
    Skeleton *skeleton;
    char pad1C[0x18];
} Model;

typedef struct Placement {
    char pad00[0x40];
    int path;
    unsigned char model;
    char pad45[0x1F];
    unsigned int enabled : 1;
    unsigned int others : 31;
    char pad68[0x18];
} Placement;

typedef struct Asset {
    char pad00[4];
    Model *models;
    char pad08[4];
    Placement *placements;
    char pad10[0x14];
    int id;
    char pad28[8];
    unsigned int placement_count;
    char pad34[8];
    unsigned char model_count;
    char pad3D[7];
} Asset;

typedef struct AssetTable {
    char pad00[0x34];
    Asset *assets;
    unsigned int count;
} AssetTable;

typedef struct Object {
    int state;
    int kind;
    void (*update)(void);
    char pad0C[0x30];
    float distance;
    char pad40[0x2C];
    int seed;
    int index;
    int time;
} Object;

typedef struct Shape {
    char pad00[0xF4];
} Shape;

typedef struct Piece {
    char pad00[0x118];
} Piece;

typedef struct World {
    char pad00000[0x44098];
    Shape *shapes;
    int shape_count;
    Object *objects;
    int object_count;
    int active_count;
} World;

typedef struct Reader {
    char pad00[0x20];
} Reader;

typedef struct Route {
    char pad00[0x50];
} Route;

extern World D_002A8B58;
extern AssetTable *D_0015B710;
extern char D_0016F570[];
extern char D_0016F590[];

extern int rand(void);
extern void *memset(void *p, int c, unsigned int n);
extern void func_029480(Reader *reader, unsigned int first, unsigned int second, unsigned char state);
extern void *func_0D4FE0(int size, int zero, char *file, int line);
extern void func_132430(int *source);
extern void func_0F9B38(Shape *shape, Reader *reader, Model *model, Piece *pieces, int count);
extern void func_11D540(Piece *piece, Reader *reader, char *name, void *materials, Part *part);
extern void func_133E90(Route *route, Placement *placement, unsigned int seed);
extern void func_0F9EA8(Object *object, Placement *placement, Route *route);
extern void func_0F9E38(void);

static inline Asset *FindAsset(AssetTable *table, int id)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->assets[i].id == id)
            return &table->assets[i];
    }
    return 0;
}

static inline Bool IsActive(const Placement *placement)
{
    return placement->enabled && placement->path != 0;
}

static inline int PartCount(const Model *model)
{
    Skeleton *skeleton = model->skeleton;
    PartList *list;

    if (skeleton == 0)
        return 0;
    list = skeleton->list;
    if (list == 0)
        return 0;
    return list->count;
}

void func_0FA1B0(void)
{
    unsigned char used[0x80];
    Reader reader;
    Route route;
    Asset *asset;
    Model *models;
    Placement *first;
    Placement *last;
    Placement *user;
    Placement *counted;
    Placement *placement;
    int model_count;
    int total;
    int pieces;
    int i;
    int objects;
    int active;
    unsigned char *flag;
    unsigned char *end;
    int n;
    Shape *shapes;
    Shape *shape;
    Piece *piece;
    Object *object;

    D_002A8B58.shapes = 0;
    D_002A8B58.shape_count = 0;
    asset = FindAsset(D_0015B710, 0x35828482);
    if (asset == 0)
        return;
    first = asset->placements;
    last = first + asset->placement_count;
    model_count = asset->model_count;
    models = asset->models;
    memset(used, 0, model_count);
    for (user = first; user != last; user++) {
        if (IsActive(user))
            used[user->model] = 1;
    }
    total = 0;
    end = used + model_count;
    for (flag = used; flag != end; flag++)
        total += *flag;
    if (total == 0)
        return;
    pieces = 0;
    for (n = 0; n < model_count; n++) {
        if (used[n])
            pieces += PartCount(&models[n]);
    }
    func_029480(&reader, 0xFFFFFFFFu, 0xFFFFFFFFu, 1);
    shapes = func_0D4FE0(total * sizeof(Shape), 0, D_0016F570, 0x266);
    shape = shapes;
    piece = func_0D4FE0(pieces * sizeof(Piece), 0, D_0016F570, 0x267);
    for (i = 0; i != model_count; i++) {
        if (used[i]) {
            Model *model = &models[i];
            void *materials = model->materials;
            int count = PartCount(model);

            if (model->source != 0)
                func_132430(model->source);
            func_0F9B38(shape, &reader, model, piece, count);
            if (count != 0) {
                Part *part = model->skeleton->list->parts;
                int j;

                for (j = 0; j != count; j++) {
                    func_11D540(piece, &reader, D_0016F590, materials, part);
                    piece++;
                    part++;
                }
            }
            shape++;
        }
    }
    D_002A8B58.shapes = shapes;
    D_002A8B58.shape_count = total;
    objects = 0;
    for (counted = first; counted != last; counted++)
        objects += IsActive(counted);
    D_002A8B58.object_count = objects;
    D_002A8B58.objects = func_0D4FE0(objects * sizeof(Object), 0, D_0016F570, 0x297);
    object = D_002A8B58.objects;
    active = 0;
    for (placement = first; placement != last; placement++) {
        if (IsActive(placement)) {
            int seed;

            object->state = 0;
            object->kind = 5;
            object->update = func_0F9E38;
            seed = rand();
            object->time = 0;
            object->seed = seed;
            func_133E90(&route, placement, seed);
            func_0F9EA8(object, placement, &route);
            if (object->distance != 1.0e30f)
                object->index = active++;
            else
                object->index = -1;
            object++;
        }
    }
    D_002A8B58.active_count = active;
}
