/* RAC5 role
 * Symbol: func_1AE4D8
 * Name: SetCreatureState
 * Kind: inferred
 * Subsystem: Enemies / Creature states
 * Confidence: medium
 * Behavior: Changes the state of a walking creature and does nothing when
 *   the state stays the same. Leaving state 2 stops its movement. The new
 *   state decides the rest: most states start a motion, states 2 and 3 clear
 *   the speeds, state 7 marks a target object, state 9 creates an effect and
 *   continues with state 10, which releases the target and hides the creature,
 *   state 11 forgets the target, and state 13 picks a point one and a half
 *   units to the side of the hero's line and sends the creature there. The new
 *   state is stored at the end.
 * Evidence: LEVEL_02:0x1D0E38, the activate callback, passes 0xFF and the
 *   stored state byte. func_07A398 starts a motion with a blend time,
 *   func_02FF38 and func_02EAC8 set a destination for a mover, func_079BE0
 *   creates an object from the template with the searched id, and D_001F7E4C
 *   holds the creature that is active now. What kind of creature it is, and
 *   the names of the states, are unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1AE4D8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1AE4D8 */
typedef struct {
    float x;
    float z;
} Vec2;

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
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct Object Object;

typedef struct {
    char pad00[0x10];
    Vec2 velocity;
    char pad18[8];
    float speed;
    float turn;
    char pad28[7];
    unsigned char flying;
} Mover;

typedef struct {
    unsigned short slot;
    char pad02;
    unsigned char pool;
    char pad04[0x20];
} Bounds;

typedef struct {
    char pad000[0x120];
    Bounds bounds;
    char pad144[0x20];
    Object *target;
    Object *effect;
    int delay;
    unsigned char hurry;
    unsigned char active;
    unsigned char submode;
} Runtime;

struct Object {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    unsigned char marks;
    char pad47[0xD];
    Mover *mover;
    Runtime *runtime;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    Matrix matrix;
    char pad40[0x920];
    unsigned long flags;
} Hero;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Slot;

typedef struct {
    char pad00[0x64];
    Slot *slots;
} Pool;

extern Table *D_001F5E10;
extern Object *D_001F7E4C;
extern float D_00214938;
extern Pool D_0021B3F8[];
extern Hero D_00220E40;

extern int rand(void);
extern float sqrtf(float x);
extern void func_07A1C8(Object *object, float time, unsigned int motion);
extern void func_07A398(Object *object, unsigned int motion, float blend, int a, int b, float start);
extern int func_07A4B0(Object *object);
extern Object *func_079BE0(Entry *entry, unsigned int id, Object *parent, int slot);
extern void func_15FAB0(Object *object);
extern int func_02EAC8(Mover *mover, Vec4 *place, Vec4 *from);
extern unsigned char func_02FF38(Mover *mover, Vec4 *place, Vec4 *from, int flag);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int RandomIndex(int count)
{
    return rand() % count;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float Dot(const Vec2 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void Stop(Mover *mover)
{
    mover->velocity.x = 0.0f;
    mover->velocity.z = 0.0f;
}

static __inline__ void ClearSpeed(Mover *mover)
{
    mover->speed = 0.0f;
    mover->turn = 0.0f;
}

static __inline__ void Play(Object *object, unsigned int motion, float start)
{
    func_07A398(object, motion, 0.15f, 0, 1, start);
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    Table *table = D_001F5E10;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int id, unsigned int key, Object *parent)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_079BE0(entry, key, parent, 0xFF);
}

static __inline__ void SetFlags(Bounds *bounds, unsigned short flags)
{
    if (bounds->slot != 0xFFFF) {
        Slot *slot = &D_0021B3F8[bounds->pool].slots[bounds->slot];

        slot->flags = flags;
    }
}

static __inline__ void Between(Vec2 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec2 *b, float k)
{
    out->x = a->x + b->x * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Normalize(Vec2 *v)
{
    float length = Sqrt(v->x * v->x + v->z * v->z);
    float scale = 1.0f / length;

    v->x = scale * v->x;
    v->z = scale * v->z;
}

void func_1AE4D8(Object *object, unsigned char old, unsigned char state)
{
    Mover *mover;
    Runtime *runtime;

    if (old == state)
        return;
    mover = object->mover;
    runtime = object->runtime;
    if (old == 2)
        Stop(mover);
    switch (state) {
    case 0:
        object->flags &= ~0x20;
        func_07A1C8(object, 0.0f, 10);
        break;
    case 1:
        Play(object, 4, 0.0f);
        break;
    case 2:
        ClearSpeed(mover);
        Stop(mover);
        Play(object, 5, mover->speed);
        break;
    case 3:
        object->timer = (float)(RandomIndex(30) + 30);
        ClearSpeed(mover);
        Stop(mover);
        Play(object, 1, mover->speed);
        break;
    case 4:
        Play(object, (rand() & 1) | 2, 0.0f);
        break;
    case 5:
        runtime->hurry = 1;
        mover->speed = *Min(&mover->speed, &D_00214938);
        break;
    case 6:
        runtime->hurry = 1;
        break;
    case 7:
        if (func_07A4B0(object) != 8)
            Play(object, 8, 0.0f);
        runtime->target->marks |= 2;
        break;
    case 8:
        D_00220E40.flags |= 0x40000000000UL;
        if (rand() & 1)
            Play(object, 6, 0.0f);
        else
            Play(object, 7, 0.0f);
        break;
    case 9:
        runtime->effect = Spawn(0x69657FF4, 0x6ED845E1, object);
    case 10:
        runtime->target->marks &= ~2;
        if (old != 9)
            func_15FAB0(runtime->target);
        if (D_001F7E4C == object)
            D_001F7E4C = 0;
        object->flags |= 0x20;
        SetFlags(&runtime->bounds, 0x20);
        break;
    case 11:
        if (object == D_001F7E4C) {
            D_001F7E4C = 0;
            D_00220E40.flags |= 0x40000000000UL;
        }
        if (runtime->target != 0) {
            runtime->target->marks &= ~2;
            runtime->target = 0;
        }
        Play(object, 0, 0.0f);
        break;
    case 12:
        runtime->submode = 0;
        Play(object, 9, 0.0f);
        break;
    case 13: {
        Vec2 away;
        Vec2 side;
        Vec4 place;
        int front;
        Hero *hero = &D_00220E40;

        Between(&away, &object->matrix.position, &hero->matrix.position);
        Normalize(&away);
        front = Dot(&away, &hero->matrix.right) >= 0.0f;
        side.x = away.z;
        side.z = -away.x;
        if ((Dot(&side, &hero->matrix.right) >= 0.0f) != front) {
            side.x = -away.z;
            side.z = away.x;
        }
        place = object->matrix.position;
        AddScaled(&place, &place, &side, 1.5f);
        if (mover->flying) {
            if (!func_02FF38(mover, &place, &object->matrix.position, 0)) {
                AddScaled(&place, &object->matrix.position, &side, -1.5f);
                func_02FF38(mover, &place, &object->matrix.position, 0);
            }
        } else {
            if (!func_02EAC8(mover, &place, &object->matrix.position)) {
                AddScaled(&place, &object->matrix.position, &side, -1.5f);
                func_02EAC8(mover, &place, &object->matrix.position);
            }
        }
        Play(object, 8, 0.0f);
        break;
    }
    }
    object->state = state;
}
