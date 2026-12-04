/* Resolves horizontal overlap between two actors and updates their contact
 * averages. The single movable actor takes the full displacement.
 */
typedef struct Actor Actor;

typedef struct {
    char pad0[0x28];
    void (*moved)(Actor *actor);
} ActorCallbacks;

typedef struct {
    char pad0[0x10];
    ActorCallbacks *callbacks;
} ActorClass;

struct Actor {
    char pad0[0x20];
    float axis[4];
    float position[4];
    ActorClass *kind;
};

typedef struct {
    char pad0[0x10];
    char *volume;
    char pad14[4];
    char *context;
} Obj;

typedef struct {
    Actor *actor;
    Obj *contact;
    float averageX;
    float averageZ;
    char pad10[9];
    unsigned char flag;
} Rec;

typedef struct {
    Rec *rec;
    char pad4[0x14];
    unsigned int count;
    char pad1C[4];
} Avg;

extern float sqrtf(float);
extern int func_0312C8(Obj *object, float *position, int check);
extern void func_185650(Avg *average, float x, float z);

static __inline__ float Normalize(float *direction)
{
    float length2 = direction[0] * direction[0] +
                    direction[1] * direction[1] +
                    direction[2] * direction[2];
    float length;
    float scale;

    if (length2 < 0x1p-22f)
        return 0.0f;
    length = sqrtf(length2);
    scale = 1.0f / length;
    direction[0] *= scale;
    direction[1] *= scale;
    direction[2] *= scale;
    return length;
}

static __inline__ void Move(Actor *actor, Obj *contact, const float *direction,
                            float amount)
{
    actor->position[0] += direction[0] * amount;
    actor->position[2] += direction[2] * amount;
    func_0312C8(contact, actor->position, 1);
    if (actor->kind->callbacks->moved != 0)
        actor->kind->callbacks->moved(actor);
}

static __inline__ float Dot(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void func_183F28(Avg *averages, int first, int second, float *firstDirection,
              float *secondDirection, float distance)
{
    Rec *firstRecord = averages[first].rec;
    Rec *secondRecord = averages[second].rec;
    Actor *a = firstRecord->actor;
    Actor *b = secondRecord->actor;
    float separation[4];
    float length;
    int useFallback = 1;

    firstDirection[1] = 0.0f;
    secondDirection[1] = 0.0f;
    Normalize(firstDirection);
    Normalize(secondDirection);
    separation[0] = b->position[0] - a->position[0];
    separation[1] = 0.0f;
    separation[2] = b->position[2] - a->position[2];
    length = Normalize(separation);
    distance -= length;
    if (length == 0.0f) {
        separation[0] = a->axis[0];
        separation[1] = a->axis[1];
        separation[2] = a->axis[2];
        separation[3] = a->axis[3];
    }

    if (firstRecord->contact != 0 && secondRecord->contact == 0) {
        Move(a, firstRecord->contact, separation, -distance);
        return;
    }
    if (firstRecord->contact == 0 && secondRecord->contact != 0) {
        Move(b, secondRecord->contact, separation, distance);
        return;
    }

    Move(a, firstRecord->contact, separation, distance * -0.5f);
    Move(b, secondRecord->contact, separation, distance * 0.5f);
    if (Dot(firstDirection, separation) > 0.0f) {
        func_185650(&averages[first], -separation[0], -separation[2]);
        useFallback = 0;
    }
    if (Dot(secondDirection, separation) < 0.0f) {
        func_185650(&averages[second], separation[0], separation[2]);
        useFallback = 0;
    }
    if (useFallback) {
        if (__builtin_fabsf(firstDirection[0]) <= 0.00001f ||
            __builtin_fabsf(firstDirection[2]) <= 0.00001f) {
            if (__builtin_fabsf(secondDirection[0]) <= 0.00001f ||
                __builtin_fabsf(secondDirection[2]) <= 0.00001f) {
                func_185650(&averages[first], -separation[0], -separation[2]);
                func_185650(&averages[second], separation[0], separation[2]);
            } else {
                func_185650(&averages[first], -separation[0], -separation[2]);
            }
        } else {
            func_185650(&averages[second], separation[0], separation[2]);
        }
    }
}

/* GNU EE divpad yields 1480 of 1584 bytes and first differs at +0xC.
 * Revisit the record index spills and the three normalized-vector
 * temporaries, then recheck the named sqrtf sites and local helper bindings.
 */
