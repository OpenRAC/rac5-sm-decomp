/* RAC5 role
 * Symbol: func_1AE4D8
 * Name: ActivateLunaBoss
 * Kind: descriptive
 * Subsystem: Bosses / LunaBoss
 * Confidence: medium
 * Behavior: Activates the boss object. It returns -1 when func_027CA8
 *   reports the current index as already set, and otherwise sets up five
 *   animation layers, checks the seven words of its setup record, creates the
 *   companion object of class 0x5D4B05F5 and returns 0 if any of them is
 *   missing. It then links the object, installs two callbacks in its skeleton,
 *   stores three orbits with a random angle and a fixed tilt and radius,
 *   clears its timers and returns 1.
 * Evidence: The function is the activate slot of the LunaBoss class.
 *   func_091A88 and func_093E98 fill and register each layer, func_0844E0
 *   creates the companion, and func_1AF188 and func_1AFB10 are stored in the
 *   skeleton record. The tilt and radius come from the tables D_0026F870 and
 *   D_0026F880. The meaning of the byte flags and of the timers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AE4D8; one complete USA placement
 */

/* LEVEL_08.REL:0x1AE4D8 */
typedef struct Moby Moby;

typedef struct {
    char pad00[0x24];
    unsigned int signature;
    char pad28[0x1C];
} MobyClass;

typedef struct {
    char pad00[0x34];
    MobyClass *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    void *next;
    char pad04[0x0A];
    unsigned char kind;
    char pad0F;
    Moby *owner;
    void *previous;
} Link;

typedef struct {
    char bytes[0x44];
} Layer;

typedef struct {
    float x, y;
    float cosine, sine;
} Orbit;

typedef struct {
    Link link;
    Layer body;
    Layer face;
    Layer left;
    char pad0E4[0x28];
    MobyClass *projectile;
    char pad110[4];
    Layer right;
    Layer aura;
    int count;
    char pad1A0[0x0C];
    Orbit orbits[3];
    char pad1DC[0x1BC];
    Moby *companion;
    int stage;
    int hits;
    float timers[2];
    char pad3AC[8];
    float phase[4];
    float scale;
    char pad3C8;
    unsigned char hurt;
    unsigned char beaten;
    unsigned char active;
} BossData;

typedef struct {
    char pad00[0xDC];
    void (*draw)(Moby *moby);
    void (*update)(Moby *moby);
} Skeleton;

typedef struct {
    void *parts[7];
} BossSetup;

struct Moby {
    char pad00[0x48];
    Skeleton *skeleton;
    char pad4C[8];
    BossSetup *setup;
    BossData *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int state;
};

extern unsigned char D_0023CB40;
extern unsigned char D_0023F02C;
extern struct {
    ClassTable *table;
} D_0024FC50;
extern char D_00251BE0[];
extern int D_00264470;
extern float D_0026F870[3];
extern float D_0026F880[3];

extern float cosf(float x);
extern int rand(void);
extern float sqrtf(float x);
extern unsigned char func_027CA8(unsigned int index);
extern Moby *func_0844E0(MobyClass *mobyClass, unsigned int key, void *matrix, int alpha);
extern void func_091A88(Layer *layer, unsigned char animation, unsigned char mode);
extern int func_093E98(Skeleton *skeleton, Layer *layer);
extern void func_1AE4C0(void);
extern void func_1AF188(Moby *moby);
extern void func_1AFB10(Moby *moby);
extern void func_22FE90(char *system);
extern void func_22FFB0(char *system);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomRange(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ float Sine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SetOrbit(Orbit *orbit, float angle, float tilt, float radius)
{
    float c1 = cosf(angle);
    float s1 = Sine(angle, c1);
    float c2 = cosf(tilt);
    float s2 = Sine(tilt, c2);

    orbit->sine = s2;
    orbit->x = c1 * radius;
    orbit->y = s1 * radius;
    orbit->cosine = c2;
}

static __inline__ MobyClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50.table->count; i++) {
        if (D_0024FC50.table->classes[i].signature == signature)
            return &D_0024FC50.table->classes[i];
    }
    return 0;
}

static __inline__ Moby *Spawn(unsigned int signature, unsigned int key, void *matrix)
{
    MobyClass *mobyClass = FindClass(signature);

    if (mobyClass == 0)
        return 0;
    return func_0844E0(mobyClass, key, matrix, 0xFF);
}

static __inline__ void AddLayer(Moby *moby, Layer *layer, int animation, int mode)
{
    func_091A88(layer, animation, mode);
    func_093E98(moby->skeleton, layer);
}

static __inline__ void Reset(Moby *moby)
{
    BossData *data = moby->data;

    data->timers[0] = 0.0f;
    data->timers[1] = 0.0f;
    data->phase[0] = 0.0f;
    data->phase[2] = 0.0f;
    data->phase[3] = 0.0f;
    data->phase[1] = 0.0f;
}

int func_1AE4D8(Moby *moby)
{
    BossSetup *setup;
    BossData *data;
    unsigned int i;

    if (func_027CA8(D_00264470 + 1))
        return -1;
    D_0023CB40 = 0;
    setup = moby->setup;
    data = moby->data;
    data->stage = 0;
    data->hits = 0;
    data->count = 0;
    AddLayer(moby, &data->body, 0x1B, 1);
    AddLayer(moby, &data->face, 0, 3);
    AddLayer(moby, &data->right, 0x25, 1);
    AddLayer(moby, &data->aura, 0x28, 1);
    AddLayer(moby, &data->left, 0x21, 1);
    if (setup->parts[0] == 0)
        return 0;
    if (setup->parts[1] == 0)
        return 0;
    if (setup->parts[2] == 0)
        return 0;
    if (setup->parts[3] == 0)
        return 0;
    if (setup->parts[4] == 0)
        return 0;
    if (setup->parts[5] == 0)
        return 0;
    data->companion = Spawn(0x5D4B05F5, 0x5D4B05F5, 0);
    if (data->companion == 0)
        return 0;
    if (setup->parts[6] == 0)
        return 0;
    data->link.owner = moby;
    data->link.kind = 2;
    data->link.previous = 0;
    data->link.next = 0;
    moby->state &= 0xFFF0FFFF;
    moby->flags |= 0x20;
    moby->skeleton->update = func_1AF188;
    moby->skeleton->draw = func_1AFB10;
    data->scale = 1.0f;
    data->hurt = 0;
    data->beaten = 0;
    data->projectile = FindClass(0x1AA45D34);
    data->active = 1;
    for (i = 0; i < 3; i++)
        SetOrbit(&data->orbits[i], RandomRange(-3.1415927410125732f, 6.2831854820251465f), D_0026F870[i], D_0026F880[i]);
    func_22FE90(D_00251BE0);
    func_22FFB0(D_00251BE0);
    Reset(moby);
    if (D_0023F02C)
        func_1AE4C0();
    return 1;
}
