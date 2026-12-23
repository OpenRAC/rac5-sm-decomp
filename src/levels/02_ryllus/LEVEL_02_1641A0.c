/* RAC5 role
 * Symbol: func_1641A0
 * Name: UpdateSpitterAttack
 * Kind: descriptive
 * Subsystem: Enemies / Attacks
 * Confidence: high
 * Behavior: Runs the attacks of a creature by its animation time. In state
 *   6, once after a third of the animation, it launches a projectile from
 *   joint 10 at the point given by func_01ACB0 and starts the muzzle effect
 *   there. In state 8, between 0.167 and 0.433 of the animation, it searches
 *   for objects within 0.75 units of joint 10 and calls the hit method of each
 *   one with a tuned power; one class of target is hit only once.
 * Evidence: func_164AB0 creates the projectile, func_0E7F48 emits the
 *   effect, and the hit method is slot 0x20 of the class record with this
 *   object as the source. The power is read from the per-level table
 *   D_0022EDA0. The names spit and bite are inferred from this use.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1641A0; one complete USA placement
 */

/* LEVEL_02.REL:0x1641A0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Object *target, int kind, int amount, Vec4 *position, Vec4 *direction, Object *source, float power);
    unsigned int key;
} Class;

typedef struct {
    char pad_00[0xC];
    unsigned short flags;
} Proxy;

typedef struct {
    char pad_00[0x48];
    Proxy proxy;
    char pad_56[0x1E];
    unsigned char bitten;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *class_40;
    char pad_44;
    unsigned char state;
    unsigned char phase;
    char pad_47[0x11];
    State *record;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix *axes;
    float angle;
    char *table;
} Shape;

typedef struct {
    int texture;
    int flags;
} Target;

extern int D_0021C4C4;
extern int D_0022F770;
extern float D_0022EDA0[][4][4];
extern char D_003AAF38[];

extern float func_083378(Object *object);
extern void func_083968(Object *object, Vec4 *position, int joint);
extern Vec4 *func_01ACB0(void);
extern void func_164AB0(Object *owner, Vec4 *from, Vec4 *to);
extern void func_0E7F48(Target *target, Shape *shape, int count, float a, float b);
extern unsigned int func_01CD48(Object **out, int max, Vec4 *position, int include, int exclude, int kinds, int shape, float radius);
extern int func_028A78(void);

static __inline__ float GetTuning(int column)
{
    return D_0022EDA0[D_0022F770 - 1][func_028A78()][column];
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ Vec4 *GetPosition(Matrix *matrix)
{
    return &matrix->position;
}

static __inline__ void Spit(Object *object)
{
    Matrix matrix;
    Shape shape;
    Target target;

    func_083968(object, GetPosition(&matrix), 10);
    matrix.position.w = 1.0f;
    func_164AB0(object, GetPosition(&matrix), func_01ACB0());
    object->phase = 1;
    Copy(&matrix.up, &object->forward);
    Copy(&matrix.right, &object->right);
    Copy(&matrix.forward, &object->up);
    shape.axes = &matrix;
    shape.table = D_003AAF38;
    shape.angle = 0.7853982f;
    target.texture = D_0021C4C4;
    target.flags = 0;
    func_0E7F48(&target, &shape, 100, 0.0f, 0.0f);
}

void func_1641A0(Object *object)
{
    State *record = object->record;
    float time;

    object->flags &= ~0x40000;
    time = func_083378(object);
    if (object->state == 6 && object->phase == 0 && time >= 0.33333334f)
        Spit(object);
    if (object->state == 8 && time >= 0.16666667f && time <= 0.43333334f) {
        Proxy *proxy = &record->proxy;
        Vec4 position;
        Object *list[32];
        unsigned int count;
        unsigned int i;

        func_083968(object, &position, 10);
        proxy->flags |= 8;
        count = func_01CD48(list, 32, &position, 0x129, 0x101, 0xFFFF, 1, 0.75f);
        proxy->flags &= ~8;
        for (i = 0; i < count; i++) {
            Object *target = list[i];
            Class *class_40 = target->class_40;

            if (class_40->hit != 0 && (class_40->key != 0xC7358C6B || record->bitten == 0)) {
                class_40->hit(target, 2, 2, &object->position, 0, object, GetTuning(2));
                record->bitten = 1;
            }
        }
    }
}
