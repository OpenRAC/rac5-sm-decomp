/* RAC5 role
 * Symbol: func_18E370
 * Name: UpdateLvl3Hooks
 * Kind: inferred
 * Subsystem: Moby classes / Lvl3Hooks
 * Confidence: medium
 * Behavior: Per-frame update of the hook line that brings enemies into an
 *   arena in four waves. It waits until a point enters its volume, resets the
 *   exit part, sets a fixed camera that looks from one constant point to
 *   another and goes to the delivery state. There it sends the hooks of the
 *   current wave one after another at a fixed interval; in the first wave the
 *   camera follows the first enemy. After a delay of 3 seconds it waits until
 *   no enemy of the wave is active, counts the wave and, when all hooks are
 *   hidden, starts the next one. After the fourth wave it frees the blocker,
 *   resets the entrance and exit parts and sets a progress bit.
 * Evidence: The class name Lvl3Hooks is the one the worklist gives for this
 *   function; func_18EBB0 and func_18EC20 select the list and the number of
 *   enemies of a wave, func_18EC80 and func_18ED78 place and move them. The
 *   matrix D_003B1B98 is passed to the accepted CAMERA_SetSystemUpdate. That
 *   the objects are enemies is concluded from the wait for their active flag.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18E370; one complete USA placement
 */

/* LEVEL_03.REL:0x18E370 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    int unk00;
    Vec4 *points;
} Path;

typedef struct {
    int unk00;
    int target;
    int unk08;
    Path *path;
    char pad10[0x15];
    unsigned char active;
} PartConfig;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    PartConfig *config;
    char pad58[9];
    unsigned char visible;
    char pad62[2];
    int flags;
    char pad68[8];
    float timer;
} Part;

typedef struct {
    void *volume;
    Part *entrance;
    Part *exit;
    Path *path;
    int unk10;
    unsigned int count;
    char pad18[0x68];
    Part *hooks[8];
    Part *machine;
    int unkA4;
    Part *blocker;
    int target;
} Info;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    unsigned char wave;
    char pad47[0xD];
    Info *info;
    char pad58[0x18];
    float timer;
} Object;

extern float D_002212CC;
extern Vec4 D_002212F8;
extern Vec4 D_00221308;
extern Vec4 D_00230D88;
extern Matrix D_003B1B98;

extern float sqrtf(float x);
extern void func_001088(int camera, void *update, Matrix *matrix);
extern char D_00001398[];
extern void func_003750(int first, int second, float x, float y);
extern void func_01A0B0(Vec4 *out);
extern void func_027360(int index, unsigned char set, unsigned char clear);
extern int func_084588(void *volume, Vec4 *point);
extern void func_087C40(unsigned int value);
extern Part **func_18EBB0(Object *object);
extern int func_18EC20(Object *object);
extern void func_18EC80(Object *object);
extern void func_18ED78(Object *object);
extern void func_18EF00(Object *object);

static inline void Copy3(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Normalize(Vec4 *v)
{
    float square = Dot(v, v);
    float scale;

    if (!(square < 2.384185791015625e-07f)) {
        scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void SetAxes(Matrix *matrix, const Vec4 *up)
{
    Normalize(&matrix->forward);
    matrix->forward.w = 0.0f;
    Cross(&matrix->right, up, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static inline void SetAffine(Matrix *matrix)
{
    matrix->right.w = 0.0f;
    matrix->up.w = 0.0f;
    matrix->forward.w = 0.0f;
    matrix->position.w = 1.0f;
}

static inline void LookAt(Matrix *matrix, const Vec4 *from, const Vec4 *to, const Vec4 *up)
{
    Copy4(&matrix->position, from);
    Subtract(&matrix->forward, to, from);
    SetAxes(matrix, up);
}

static inline void Aim(Matrix *matrix, const Vec4 *to, const Vec4 *up)
{
    Subtract(&matrix->forward, to, &matrix->position);
    SetAxes(matrix, up);
}

static inline void ResetPart(Part *part)
{
    Copy3(&part->matrix.position, part->config->path->points);
    part->mode = 1;
    part->timer = 0.0f;
}

static inline int AnyActive(Part **list, unsigned int count)
{
    unsigned int i;
    int found = 0;

    for (i = 0; i < count; i++) {
        if (list[i] && (list[i]->flags & 1)) {
            found = 1;
            break;
        }
    }
    return found;
}

static inline int AnyVisible(Info *info)
{
    unsigned int i;
    int found = 0;

    for (i = 0; i < 8; i++) {
        if (info->hooks[i]->visible & 1) {
            found = 1;
            break;
        }
    }
    return found;
}

void func_18E370(Object *object, float elapsed)
{
    Info *info = object->info;

    switch (object->mode) {
    case 0: {
        Vec4 point;

        func_01A0B0(&point);
        if (func_084588(info->volume, &point))
            object->mode = 1;
        break;
    }
    case 1:
        if (info->blocker)
            info->blocker->flags |= 0x10;
        ResetPart(info->exit);
        object->mode = 2;
        func_001088(0, D_00001398, &D_003B1B98);
        object->wave = 0;
        LookAt(&D_003B1B98, &D_00221308, &D_002212F8, &D_00230D88);
        SetAffine(&D_003B1B98);
        break;
    case 2:
        if (object->timer <= 0.0f) {
            info->count++;
            if (func_18EC20(object) < info->count) {
                info->count--;
            } else {
                object->timer = D_002212CC;
                func_18EC80(object);
            }
        }
        if (object->wave == 0) {
            Part **list = func_18EBB0(object);

            Aim(&D_003B1B98, &list[0]->matrix.position, &D_00230D88);
            SetAffine(&D_003B1B98);
            func_087C40(0);
        }
        info->machine->config->active = 0;
        func_003750(10, 2, -0.5f, 1.0f);
        func_18ED78(object);
        break;
    case 3:
        info->machine->config->active = 1;
        object->timer += elapsed;
        if (object->timer >= 3.0f)
            object->mode = 5;
        break;
    case 5: {
        Part **list = func_18EBB0(object);

        if (!AnyActive(list, func_18EC20(object))) {
            object->mode = 4;
            object->wave++;
        }
        break;
    }
    case 4:
        if (object->wave == 4) {
            object->mode = 6;
        } else if (!AnyVisible(info)) {
            object->mode = 2;
            info->count = 0;
            object->timer = 0.0f;
            info->hooks[0]->matrix.position.x = info->path->points->x;
        }
        break;
    case 6:
        if (info->blocker)
            info->blocker->flags &= ~0x10;
        func_027360(0x30, 1, 0xFF);
        ResetPart(info->entrance);
        info->exit->config->target = info->target;
        ResetPart(info->exit);
        object->mode++;
        break;
    }
    func_18EF00(object);
}
