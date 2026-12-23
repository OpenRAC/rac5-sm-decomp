/* RAC5 role
 * Symbol: func_173A10
 * Name: PickFreeGoal
 * Kind: descriptive
 * Subsystem: AI / Movement
 * Confidence: high
 * Behavior: Looks for a goal position for an enemy and stores it. Up to ten
 *   times it takes a random point 5 to 10 units away, or a point from the area
 *   of the enemy, moves it to allowed ground and corrects it by 0.4 of the
 *   displacement when asked. A point is accepted when the ground is at most
 *   0.5 below it and nothing stands between it and the target; then 1 is
 *   returned. After ten tries the present position is corrected, stored and 0
 *   is returned.
 * Evidence: func_086FC0 returns a point of an area, func_030A18 corrects a
 *   position, func_020C30 is the ground probe with a depth measured from
 *   D_00244FF8, and func_173D58 casts a ray. The state change
 *   LEVEL_07:0x173170 calls it for state 5.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x173A10; one complete USA placement
 */

/* LEVEL_07.REL:0x173A10 */
typedef unsigned int u32;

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
    float x;
    float z;
} Vec2;

typedef struct {
    Vec2 goal;
    char pad08[0x34];
    void *area;
    char pad40[4];
    unsigned char push;
} Vars;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x18];
    Vars *vars;
} Object;

typedef struct {
    char data[0x20];
} Contact;

typedef struct {
    char pad00[0xC];
    float depth;
} World;

extern World D_00244FF8;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float fabsf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern int func_020C30(float depth, float *distance, Contact *contact, Vec3 *position, int mask, int flags);
extern int func_030A18(Vars *vars, float *position, int check);
extern void func_086FC0(void *area, Vec3 *position);
extern unsigned char func_173D58(Object *object, int position);

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec2 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline long IsZero(float x)
{
    unsigned char zero = fabsf(x) <= 1e-05f;

    return zero;
}

static inline void Clear(Vec4 *position)
{
    memset(position, 0, sizeof(Vec4));
    position->w = 1.0f;
}

static inline void SetGoal(Vars *vars, Vec4 *position)
{
    vars->goal.x = position->x;
    vars->goal.z = position->z;
}

static inline void RandomOffset(Vec4 *out)
{
    float angle = RandomUnit() * 2.0f * 3.1415927410125732f;

    out->x = cosf(angle);
    out->z = sinf(angle);
}

static inline void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = in->x * scale;
    out->z = in->z * scale;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->z = a->z + b->z;
}

static inline float GetDrop(Vec4 *position)
{
    Contact contact;
    float distance = 100.0f;

    func_020C30(position->y - D_00244FF8.depth, &distance, &contact, (Vec3 *)position, 0x28, 0);
    return distance;
}

static inline float RandomRange(float low, float high)
{
    return RandomUnit() * (high - low) + low;
}

int func_173A10(Object *object)
{
    Vars *vars = object->vars;
    u32 i;
    Vec4 position;

    for (i = 0; i < 10; i++) {
        Vec2 wanted;
        Vec2 step;

        Clear(&position);
        if (vars->area == 0) {
            RandomOffset(&position);
            Scale(&position, &position, RandomRange(5.0f, 10.0f));
            Add(&position, &position, &object->position);
        } else {
            func_086FC0(vars->area, (Vec3 *)&position);
            position.y = object->position.y;
        }
        wanted.x = position.x;
        wanted.z = position.z;
        func_030A18(vars, &position.x, 0);
        if (vars->push) {
            float dx = wanted.x - position.x;

            if (!IsZero(dx)) {
                float dz = wanted.z - position.z;

                if (!IsZero(dz)) {
                    step.x = dx;
                    step.z = dz;
                    AddScaled(&position, &position, &step, 0.4f);
                }
            }
        }
        position.y = object->position.y + 0.25f;
        if (!(GetDrop(&position) > 0.5f) && func_173D58(object, (int)&position)) {
            SetGoal(vars, &position);
            return 1;
        }
    }
    Clear(&position);
    position.x = object->position.x;
    position.z = object->position.z;
    func_030A18(vars, &position.x, 0);
    SetGoal(vars, &position);
    return 0;
}
