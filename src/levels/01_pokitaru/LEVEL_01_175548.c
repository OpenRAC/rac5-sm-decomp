/* RAC5 role
 * Symbol: func_175548
 * Name: DrawEntryBatch
 * Kind: descriptive
 * Subsystem: Lightweight models / Batch drawing
 * Confidence: high
 * Behavior: Walks the groups of a draw request and adds one render record
 *   per visible entry to the shared batch. The owner object is tested once per
 *   frame against the view with a sphere half a forward length ahead of it and
 *   the result is cached; each entry is then tested with its own scaled
 *   sphere. The inner walk ends early when the batch is full. The batch cursor
 *   is advanced and the records are drawn when at least one was added.
 * Evidence: The frame number D_001F3FB8 guards the cached flag, func_07B3A8
 *   and func_07B460 are the accepted sphere tests against the view planes,
 *   func_034880 fills one 144-byte record and func_035788 draws the range from
 *   the cursor of D_002330F8. Which model class uses this callback is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x175548; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x175548 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Sphere {
    Vec3 center;
    float radius;
} Sphere;

typedef struct Transform {
    Vec3 x;
    Vec3 y;
    Vec3 z;
    Vec3 pos;
} Transform;

typedef struct RenderRecord {
    char pad00[0x90];
} RenderRecord;

typedef struct RenderPool {
    char pad0000[0x1A9C];
    RenderRecord *cursor;
    RenderRecord *end;
} RenderPool;

typedef struct RenderContext {
    int words[8];
} RenderContext;

typedef struct Bounds {
    char pad00[4];
    float reach;
    char pad08[8];
    float width;
    float height;
} Bounds;

typedef struct Cache {
    unsigned int frame;
    int visible;
} Cache;

typedef struct Obj {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x18];
    Bounds *bounds;
    Cache *cache;
} Obj;

typedef struct Entry {
    Obj *obj;
    char pad04[0x18];
} Entry;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Entry *entries;
    unsigned int count;
} Group;

typedef struct Mesh {
    char pad00[0x10];
    float radius;
} Mesh;

typedef struct Request {
    char pad00[8];
    Group *groups;
    char pad0C[0x10];
    Mesh mesh;
} Request;

extern RenderPool D_002330F8;
extern unsigned int D_001F3FB8;

extern float sqrtf(float x);
extern void func_034098(RenderContext *context, unsigned int a, unsigned int b, int c);
extern int func_07B3A8(Sphere *sphere);
extern float func_175A68(Entry *entry, Transform *m);
extern int func_07B460(Sphere *sphere);
extern void func_034880(RenderRecord *record, Mesh *mesh, Transform *m, Vec3 *pos, unsigned int color, int clip, float scale);
extern void func_035788(int a, RenderRecord *records, int count, Mesh *mesh, RenderContext *context, int b, int c);

static inline float *MaxRef(float *a, float *b)
{
    return *a > *b ? a : b;
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void ScaleBy(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void AddTo(Vec3 *v, Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline int IsVisible(Entry *entry)
{
    Bounds *bounds = entry->obj->bounds;
    Cache *cache = entry->obj->cache;
    Sphere sphere;

    if (cache->frame != D_001F3FB8) {
        cache->frame = D_001F3FB8;
        Copy(&sphere.center, &entry->obj->forward);
        ScaleBy(&sphere.center, 0.5f);
        AddTo(&sphere.center, &entry->obj->pos);
        sphere.radius = bounds->reach + *MaxRef(&bounds->width, &bounds->height);
        cache->visible = func_07B3A8(&sphere);
    }
    return cache->visible;
}

static inline int Classify(Vec3 *center, float radius)
{
    Sphere sphere;

    Copy(&sphere.center, center);
    sphere.radius = radius;
    return func_07B460(&sphere);
}

static inline RenderRecord *Advance(RenderRecord *record, int count)
{
    return record + count;
}

void func_175548(Request *request)
{
    RenderContext context;
    Transform m;
    Mesh *mesh = &request->mesh;
    RenderRecord *begin = D_002330F8.cursor;
    int room = D_002330F8.end - begin;
    RenderRecord *end = begin + room;
    RenderRecord *cursor = begin;
    Group *group;
    Entry *entry;
    Entry *last;
    int clip;
    int count;
    float radius;
    float inverse;

    if (begin < end) {
        func_034098(&context, 0xFFFFFFFF, 0xFFFFFFFF, 1);
        for (group = request->groups; group != 0; group = group->next) {
            entry = group->entries;
            last = entry + group->count;
            for (; entry != last; entry++) {
                if (IsVisible(entry)) {
                    radius = request->mesh.radius * func_175A68(entry, &m);
                    clip = Classify(&m.pos, radius);
                    if (clip != 0) {
                        inverse = 1.0f / Length(&m.z);
                        func_034880(cursor, mesh, &m, &m.pos, 0xFFFFFFFF, clip, inverse);
                        cursor++;
                        if (cursor == end)
                            break;
                    }
                }
            }
        }
        count = cursor - begin;
        D_002330F8.cursor += count;
        if (count > 0)
            func_035788(0, begin, count, mesh, &context, 0, 0);
    }
}
