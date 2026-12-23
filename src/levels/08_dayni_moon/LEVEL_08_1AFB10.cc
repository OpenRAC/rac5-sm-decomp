/* RAC5 role
 * Symbol: func_1AFB10
 * Name: DrawLunaBossAttachments
 * Kind: descriptive
 * Subsystem: Bosses / Luna
 * Confidence: medium
 * Behavior: Draw callback of the Luna boss. Spreads seven tail parts evenly
 *   from joint 28 to joint 29 while the tail is active. In one state it draws
 *   glows at joints 38 and 41 and, at random, fires from one of them toward
 *   the floor in front. It then places the companion object on joint 52 and
 *   advances four trails with the emitter record D_00251BE0. Returns nothing.
 * Evidence: The activation function LEVEL_08:0x1AE4D8 installs this callback
 *   in the skeleton and stores the companion at 0x398. func_084F28 and
 *   func_085008 read joints, func_1AF750 draws the glow quads, func_1897B0
 *   places a part, and func_230578, func_2300E8, func_230270 and func_230598
 *   are the shared trail functions. What the seven parts look like is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AFB10; one complete USA placement
 */

/* LEVEL_08.REL:0x1AFB10 */
extern "C" {
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    Vec3 direction;
    Vec3 next_position;
    Vec3 next_direction;
    float phase[2];
} Trail;

typedef struct {
    int first;
    int second;
    float width;
    float width_change;
    char layers[1];
} TrailSetup;

typedef struct {
    Matrix matrix;
} Moby;

typedef struct {
    char pad_000[0xE4];
    Vec3 anchor;
    char pad_0F0[0xEC];
    void *tail[7];
    Trail trails[4];
    Moby *companion;
    char pad_39C[0x2E];
    unsigned char tail_active;
    unsigned char trails_reset;
} Data;

typedef struct {
    char pad_00[0x34];
    float height;
} Floor;

typedef struct {
    Floor *floor;
} Config;

typedef struct {
    Matrix matrix;
    char pad_40[4];
    unsigned char pose;
    unsigned char state;
    unsigned char phase;
    char pad_47[0xD];
    Config *config;
    Data *data;
} Boss;

extern unsigned int D_0023CB38;
extern TrailSetup D_00251BE0;
extern int D_0026F760[4];

extern int rand(void);
extern float sqrtf(float x);
extern float func_084F28(Boss *boss, Matrix *out, int joint);
extern void func_085008(Boss *boss, Vec4 *out, int joint);
extern int func_115CD8(int batch, Trail *trail, char *layers, int count, Vec4 *right, Vec4 *up, Vec4 *forward, Vec3 *position, float width);
extern void func_1897B0(void *part, Boss *boss, Vec4 *position);
extern void func_1AF750(Matrix *matrix);
extern void func_1B4058(Vec4 *from, Vec4 *to);
extern void func_2300E8(Trail *trail, TrailSetup *setup, Vec4 *position, Vec4 *direction);
extern void func_230270(Trail *trail, TrailSetup *setup, float t);
extern int func_230578(int count);
extern void func_230598(TrailSetup *setup, int count);

void func_1AFB10(Boss *boss);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline bool RandomBit()
{
    return rand() >> 30;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(Vec4 *out, const Vec4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *v, float k)
{
    out->x += v->x * k;
    out->y += v->y * k;
    out->z += v->z * k;
}

static inline void Normalize(Vec4 *out, const Vec4 *v)
{
    float length = Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    float inverse = 1.0f / length;

    out->x = inverse * v->x;
    out->y = inverse * v->y;
    out->z = inverse * v->z;
}

static inline int Emit(int batch, Trail *trail, TrailSetup *setup, Matrix *matrix, float t)
{
    func_230270(trail, setup, t);
    return func_115CD8(batch, trail, setup->layers, 2, &matrix->right, &matrix->up, &matrix->forward, &trail->next_position, setup->width + setup->width_change * t);
}

void func_1AFB10(Boss *boss)
{
    Data *data = boss->data;

    if (data->tail_active) {
        Vec4 position;
        Vec4 step;

        func_085008(boss, &position, 28);
        func_085008(boss, &step, 29);
        step.x = (step.x - position.x) * 0.16666667f;
        step.y = (step.y - position.y) * 0.16666667f;
        step.z = (step.z - position.z) * 0.16666667f;
        for (unsigned int i = 0; i < 7; i++) {
            func_1897B0(data->tail[i], boss, &position);
            Add(&position, &step);
        }
    }
    if (boss->state == 2 && boss->phase == 0) {
        Vec4 target;
        Matrix joint;
        int side = 0;
        Config *config;

        if ((D_0023CB38 & 3) == 0)
            side = RandomBit() + 1;
        config = boss->config;
        func_084F28(boss, &joint, 38);
        func_1AF750(&joint);
        if (side == 1) {
            target.x = boss->matrix.position.x + 0.75f;
            target.y = config->floor->height;
            target.z = boss->matrix.position.z + 10.0f;
            func_1B4058(&joint.position, &target);
        }
        func_084F28(boss, &joint, 41);
        func_1AF750(&joint);
        if (side == 2) {
            target.x = boss->matrix.position.x - 0.75f;
            target.y = config->floor->height;
            target.z = boss->matrix.position.z + 10.0f;
            func_1B4058(&joint.position, &target);
        }
    } else if (boss->state == 9) {
        func_085008(boss, (Vec4 *)&data->anchor, 35);
    }

    Matrix matrix;

    func_084F28(boss, &matrix, 52);

    Moby *companion = data->companion;

    Copy(&companion->matrix.forward, &matrix.right);
    Copy(&companion->matrix.up, &matrix.forward);
    Copy(&companion->matrix.right, &matrix.up);
    Copy(&companion->matrix.position, &matrix.position);
    companion->matrix.right.w = 0.0f;
    companion->matrix.up.w = 0.0f;
    companion->matrix.forward.w = 0.0f;
    companion->matrix.position.w = 1.0f;
    if (boss->state != 4) {
        int batch = func_230578(4);

        for (unsigned int i = 0; i < 4; i++) {
            Trail *trail = &data->trails[i];
            Vec4 direction;
            Matrix joint;

            func_084F28(boss, &joint, D_0026F760[i]);
            Normalize(&direction, &joint.right);
            direction.x = -direction.x;
            direction.y = -direction.y;
            direction.z = -direction.z;
            Normalize(&joint.right, &joint.forward);
            AddScaled(&joint.position, &direction, 0.4f);
            Copy(&joint.forward, &direction);
            if (data->trails_reset)
                func_2300E8(trail, &D_00251BE0, &joint.position, &joint.forward);
            Copy(&trail->position, &trail->next_position);
            Copy(&trail->direction, &trail->next_direction);
            Copy(&trail->next_position, &joint.position);
            Copy(&trail->next_direction, &joint.forward);
            if (batch)
                batch = Emit(batch, trail, &D_00251BE0, &joint, 0.0f);
        }
        if (batch)
            func_230598(&D_00251BE0, 4);
        data->trails_reset = 0;
    }
}
