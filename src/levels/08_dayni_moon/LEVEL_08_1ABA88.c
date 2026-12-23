/* RAC5 role
 * Symbol: func_1ABA88
 * Name: Level08Cutscene01::update
 * Kind: descriptive
 * Subsystem: Cutscenes / Moby classes
 * Confidence: high
 * Behavior: Per-frame update of cutscene 01 of the level. Stage 0 waits
 *   until the hero enters a volume; when the scene was seen before it releases
 *   the guard and the door at once and goes to stage 4, otherwise it installs
 *   the camera matrix and starts motion 3. Stage 1 waits for the end of that
 *   motion, stage 2 moves the camera by a fixed step per frame and releases
 *   the guard after 30 frames, stage 3 counts down, returns the camera to the
 *   game and places the hero at the exit, and stage 4 only counts down. The
 *   guard is activated and the object removed at the end.
 * Evidence: The class table names the update method of Level08Cutscene01,
 *   and LEVEL_08:0x1AB758 fills the setup and the step. func_001138 and
 *   func_0010F0 remove and install a camera callback, func_08FE38 switches the
 *   game mode and func_0845F8 removes the object. That func_0284E0 tells
 *   whether the scene was seen is inferred from the shortened branch.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1ABA88; one complete USA placement
 */

/* LEVEL_08.REL:0x1ABA88 */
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
    Vec4 rows[3];
    Vec4 position;
} Matrix;

typedef struct Volume Volume;
typedef struct Object Object;

typedef struct {
    Volume *entry;
    Object *door;
    Object *guard;
    Object *trigger;
    Object *start;
    Object *end;
    Object *hidden;
    Object *exit;
} Setup;

typedef struct {
    char pad00[0xC];
    unsigned char active;
} GuardSetup;

typedef struct {
    Matrix view;
    Vec4 step;
} Work;

struct Object {
    Matrix matrix;
    char pad40[5];
    unsigned char stage;
    char pad46[0x0E];
    union {
        Setup *scene;
        GuardSetup *guard;
    } setup;
    Work *work;
    char pad5C[4];
    int handle;
    int flags;
    char pad68[8];
    float timer;
};

extern Object D_002843D0;
extern unsigned char D_00237F8E;
extern Matrix D_0027EE78;
extern int D_00264470;

extern float fabsf(float x);
extern int func_08C780(const Volume *volume, const Vec4 *point);
extern int func_0284E0(int context, int handle);
extern void func_08FE38(unsigned int mask);
extern void func_084AC8(Object *object, float time, unsigned int motion);
extern void *func_001370(float *scale, float *angle, int system, void *data);
extern void func_0010F0(int system, void *(*update)(float *scale, float *angle, int system, void *data), Matrix *view);
extern int func_084A40(Object *object, int layer);
extern void func_084C98(Object *object, unsigned int motion, float blend, int a, int b, float start);
extern void func_001138(int system);
extern void func_0845F8(Object *object, int notify);
extern void func_1F8A18(Object *object);
extern void func_1F8DD8(Object *object);
extern void func_18D3D8(Object *object);
extern void func_188B90(Object *object, int first);
extern void func_051010(Object *hero, Matrix *matrix);
extern void func_0038E8(Vec4 *vector, int a, int b, float value);

static __inline__ Vec4 *GetPosition(Object *object)
{
    return &object->matrix.position;
}

static __inline__ void SetListener(Matrix *listener)
{
    D_00237F8E = 1;
    D_0027EE78 = *listener;
}

static __inline__ void Add(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ int IsNear(float a, float b)
{
    return fabsf(a - b) <= 0.001f;
}

static __inline__ void Release(Setup *setup)
{
    func_1F8DD8(setup->guard);
    setup->guard->setup.guard->active = 0;
    func_18D3D8(setup->trigger);
    func_188B90(setup->door, 0);
}

static __inline__ void SetActive(Object *guard, int on)
{
    guard->setup.guard->active = on;
}

void func_1ABA88(Object *object)
{
    Setup *setup = object->setup.scene;
    Work *work = object->work;

    switch (object->stage) {
    case 0:
        if (setup->door->flags & 6) {
            SetActive(setup->guard, 1);
            func_1F8A18(object);
            func_0845F8(object, 1);
            break;
        }
        if (func_08C780(setup->entry, GetPosition(&D_002843D0))) {
            if (func_0284E0(D_00264470, object->handle) == 1) {
                object->stage = 4;
                Release(setup);
                object->timer = 75.0f;
            } else {
                object->flags &= ~0x20;
                func_0010F0(0, func_001370, &work->view);
                func_08FE38(0x200);
                func_084AC8(object, 0.0f, 3);
                object->stage = 1;
                setup->hidden->flags &= ~0x800;
                SetListener(&work->view);
            }
        }
        break;
    case 1:
        if (func_084A40(object, 0)) {
            object->stage = 2;
            func_084C98(object, 4, 0.15f, 0, 1, 0.0f);
            object->timer = 0.0f;
        }
        SetListener(&work->view);
        break;
    case 2:
        object->timer += 1.0f;
        Add(&work->view.position, &work->view.position, &work->step);
        if ((unsigned char)IsNear(object->timer, 30.0f))
            Release(setup);
        if (object->timer >= 60.0f) {
            object->stage = 3;
            object->timer = 45.0f;
        }
        SetListener(&work->view);
        break;
    case 3:
        if (func_084A40(object, 0))
            func_084C98(object, 7, 0.15f, 0, 1, 0.0f);
        object->timer -= 1.0f;
        SetListener(&work->view);
        if (object->timer <= 0.0f) {
            Object *exit;

            func_001138(0);
            exit = setup->exit;
            func_08FE38(2);
            func_051010(&D_002843D0, &exit->matrix);
            func_0038E8(&exit->matrix.rows[2], 0, 3, 1.0f);
            setup->guard->stage = 3;
            SetActive(setup->guard, 1);
            D_00237F8E = 0;
            func_0845F8(object, 1);
        }
        break;
    case 4:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f) {
            setup->guard->stage = 3;
            SetActive(setup->guard, 1);
            func_0845F8(object, 1);
        }
        break;
    }
}
