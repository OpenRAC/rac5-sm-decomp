/* RAC5 role
 * Symbol: func_0F5848
 * Name: EmitParticleGrid
 * Kind: descriptive
 * Subsystem: Effects / Grid particles
 * Confidence: high
 * Behavior: Takes as many particles as the grid has cells, limited by the
 *   free space of the pool of 2,048. It builds a transform from the three
 *   angles, scale and position of the settings and multiplies it with the
 *   shared transform at D_002F3D68. For every cell it stores the settings, the
 *   running index, a linked particle index or -1, the position (cell offset
 *   from the grid centre plus a random offset, transformed), a delay that
 *   grows with the index, and a lifetime. At the end the pool count is raised
 *   by the number added.
 * Evidence: The function is the cell callback that the effect setup installs
 *   when no special callback applies, and data tables also point to it. The
 *   random numbers continue the usual sequence from the seed in the settings.
 *   func_0F7140 returns a table entry plus the index and is skipped when the
 *   byte at the end of the settings is set. The meaning of the two pointers
 *   copied into each particle is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F5848, LEVEL_21.REL + 0x0F5848; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F5848 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Mat43 {
    Vec3 axis[3];
    Vec3 pos;
} Mat43;

typedef struct Dims {
    int columns;
    int rows;
} Dims;

typedef struct Limits {
    Vec3 offset;
    float delay;
    float life;
} Limits;

typedef struct Config {
    int pad00;
    Dims *dims;
    int pad08[2];
    int kind;
    Vec3 pos;
    float delay;
    float life;
    void *shape;
    void *settings;
    int pad30;
    Limits lo;
    char pad48[0xC];
    Limits hi;
    char pad68[8];
    float yaw;
    float pitch;
    float roll;
    Vec3 scale;
    float delayScale;
    float lifeScale;
    float delayStep;
    unsigned char unlinked;
    char pad95[3];
    unsigned int seed;
} Config;

typedef struct Cell {
    Config *config;
    int age;
    int id;
    int index;
    int count;
    int kind;
    Vec3 pos;
    float delay;
    float life;
    void *shape;
    void *settings;
} Cell;

typedef struct Pool {
    char pad00[0x34];
    Cell cells[0x800];
    int count;
} Pool;

extern Pool D_002A8B58;
extern Mat43 D_002F3D68;

extern float fabsf(float x);
extern void func_0EB120(Vec3 *a, Vec3 *b, Vec3 *c, float x, float y, float z);
extern void func_0ECD00(Mat43 *out, void *unused, Mat43 *in, float x, float y, float z);
extern void func_0EC3A0(Mat43 *out, Mat43 *a, Mat43 *b);
extern void func_0EABF0(Vec3 *out, Mat43 *m, Vec3 *v);
extern int func_0F7140(int index, int extra);

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Add(Vec3 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void MakeRotation(Mat43 *m, float yaw, float pitch, float roll)
{
    func_0EB120(&m->axis[0], &m->axis[1], &m->axis[2], yaw, pitch, roll);
    Set(&m->pos, 0.0f, 0.0f, 0.0f);
}

static __inline__ void ScaleMatrix(Mat43 *out, Mat43 *in, Vec3 *k)
{
    func_0ECD00(out, 0, in, k->x, k->y, k->z);
}

static __inline__ void Move(Vec3 *d, Vec3 *v)
{
    Set(d, d->x + v->x, d->y + v->y, d->z + v->z);
}

static __inline__ float Next(float x)
{
    float f;

    f = (float)(int)(x * 7.826379e-06f);
    return fabsf((x - f * 127773.0f) * 16807.0f - f * 2836.0f);
}

void func_0F5848(Config *config, int link)
{
    Mat43 m;
    Mat43 world;
    Vec4 place;
    Vec4 offset;
    Dims *dims;
    Cell *first;
    int columns;
    int rows;
    int room;
    int count;
    int total;
    int added;
    float loX;
    float scaleX;
    float loY;
    float scaleY;
    float loZ;
    float scaleZ;
    float loDelay;
    float scaleDelay;
    float loLife;
    float scaleLife;
    float seed;
    float halfColumns;
    float halfRows;
    int startRow;
    int column;
    int startColumn;
    Cell *p;
    int index;
    float r;
    float delay;
    float life;
    Mat43 *parent;
    int kind;
    void *shape;
    void *settings;
    int linked;

    first = &D_002A8B58.cells[D_002A8B58.count];
    dims = config->dims;
    room = 0x800 - D_002A8B58.count;
    if (room <= 0)
        return;
    columns = dims->columns;
    rows = dims->rows;
    count = room;
    if (columns * rows < room)
        count = columns * rows;
    total = D_002A8B58.count + count;
    added = count;
    loX = config->lo.offset.x;
    scaleX = (config->hi.offset.x - loX) * 4.6566129e-10f;
    loY = config->lo.offset.y;
    scaleY = (config->hi.offset.y - loY) * 4.6566129e-10f;
    loZ = config->lo.offset.z;
    scaleZ = (config->hi.offset.z - loZ) * 4.6566129e-10f;
    loDelay = config->lo.delay;
    scaleDelay = (config->hi.delay - loDelay) * 4.6566129e-10f;
    loLife = config->lo.life;
    scaleLife = (config->hi.life - loLife) * 4.6566129e-10f;
    seed = (float)config->seed;
    parent = &D_002F3D68;
    MakeRotation(&m, config->yaw, config->pitch, config->roll);
    ScaleMatrix(&world, &m, &config->scale);
    Move(&world.pos, &config->pos);
    func_0EC3A0(&world, &world, parent);
    p = first;
    startRow = 0;
    startColumn = startRow % columns;
    startRow = startRow / columns;
    {
        Cell *end;
        int row;

        halfColumns = (float)(columns - 1) * 0.5f;
        halfRows = (float)(rows - 1) * 0.5f;
        place.z = 0.0f;
        end = first + added;
        for (row = startRow; row < rows; row++) {
            place.y = (float)row - halfRows;
            for (column = startColumn; column < columns && p != end; column++) {
                index = p - first;
                place.x = (float)column - halfColumns;
                offset.x = loX + scaleX * seed;
                r = Next(seed);
                offset.y = loY + scaleY * r;
                r = Next(r);
                offset.z = loZ + scaleZ * r;
                r = Next(r);
                delay = (config->delay + (loDelay + scaleDelay * r) + config->delayStep * (float)index) * config->delayScale;
                r = Next(r);
                life = (config->life + (loLife + scaleLife * r)) * config->lifeScale;
                seed = r;
                kind = config->kind;
                shape = config->shape;
                settings = config->settings;
                p->config = config;
                p->age = 0;
                linked = (config->unlinked & 1) == 0;
                p->id = linked ? func_0F7140(link, index) : -1;
                p->index = index;
                p->count = count;
                p->kind = kind;
                p->delay = delay;
                p->life = life;
                p->shape = shape;
                p->settings = settings;
                Add(&p->pos, &place, &offset);
                func_0EABF0(&p->pos, &world, &p->pos);
                p++;
            }
        }
    }
    D_002A8B58.count = total;
}
