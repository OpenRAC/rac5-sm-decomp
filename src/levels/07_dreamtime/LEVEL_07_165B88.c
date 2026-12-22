/* RAC5 role
 * Symbol: func_165B88
 * Name: SetDropshipState
 * Kind: descriptive
 * Subsystem: Vehicles / DropshipC
 * Confidence: high
 * Behavior: Puts a dropship into the given state. State 3 chooses what to
 *   fly to: when the target of the current request is a group of ties it picks
 *   a random active member, or searches the group from a random end, and takes
 *   a point of that tie as the goal, otherwise it takes the position of the
 *   target; it gives up through func_166550 when no member is active. The
 *   other states take the goal from the request, copy the forward direction or
 *   a fixed one, reset the speeds, change flag bits, or measure the distance
 *   to the anchor of the request. The state is stored at +0x45.
 * Evidence: LEVEL_07_166550 and LEVEL_07_1664C8 pass the state number held
 *   in a request, and the object data matches that of the class DropshipC,
 *   whose callbacks lie directly before. The class number 0x66FEF848 belongs
 *   to TieGroup in config/levels/class_callbacks.tsv. func_1684E0 looks up the
 *   kind of the tie and func_168528 offsets the point by a table value. The
 *   names of the states are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x165B88; one complete USA placement
 */

/* LEVEL_07.REL:0x165B88 */
typedef struct Object Object;
typedef struct Data Data;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    unsigned int hash;
} Kind;

typedef struct {
    char pad_00[4];
    Vec3 *point;
} Node;

typedef struct {
    char pad_00[0x61];
    unsigned char active : 1;
    unsigned char bits_61 : 7;
} Tie;

typedef struct {
    Tie *members[8];
    unsigned int count;
} Group;

typedef struct {
    char pad_00[4];
    Node *node;
    Object *anchor;
    char pad_0C[4];
    Object *target;
    char pad_14[4];
    unsigned int state;
    char pad_1C[4];
    unsigned char keep_moving;
} Request;

struct Object {
    char pad_00[0x20];
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    float pad_3C;
    Kind *kind;
    char pad_44;
    unsigned char state;
    unsigned char turning;
    char pad_47[0x54 - 0x47];
    Group *group;
    Data *data;
    char pad_5C[0x64 - 0x5C];
    struct {
        unsigned int bits_0 : 4;
        unsigned int bit_4 : 1;
        unsigned int bit_5 : 1;
        unsigned int bits_6 : 4;
        unsigned int bit_10 : 1;
        unsigned int bits_11 : 7;
        unsigned int bit_18 : 1;
        unsigned int bits_19 : 13;
    } flags;
    char pad_68[0x70 - 0x68];
    float speed;
};

struct Data {
    char pad_00[0xA0];
    Vec3 goal;
    Vec3 direction;
    float distance;
    float value_BC;
    float value_C0;
    Request *request;
    char pad_C8[0xD8 - 0xC8];
    Tie *tie;
    char pad_DC[0x111 - 0xDC];
    unsigned char flag_111;
    unsigned char flag_112;
};

typedef struct {
    int value;
} Counter;

extern Vec3 D_0022CB78;
extern Vec3 D_0022CB58;
extern Counter D_0021B9D8;

extern int rand(void);
extern float sqrtf(float x);
extern void func_166550(Object *object);
extern int func_1684E0(Object *object, Data *data);
extern void func_168528(Object *object, Data *data, Vec3 *out, Tie *tie);

static __inline__ void Copy(Vec3 *r, const Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static __inline__ unsigned char IsInactive(Tie *tie)
{
    return !tie->active;
}

static __inline__ unsigned char RandomBool(void)
{
    return rand() >> 30 != 0;
}

static __inline__ unsigned int FromEnd(unsigned int count, unsigned int distance)
{
    return count - distance;
}

void func_165B88(Object *object, unsigned int state)
{
    Data *data = object->data;
    Request *current = data->request;

    switch (state) {
    case 1:
    case 4:
        break;
    case 2:
        data->value_BC = data->value_C0 = 0.0f;
        Copy(&data->direction, &D_0022CB78);
        data->flag_111 = 0;
        Copy(&data->goal, data->request->node->point);
        break;
    case 3: {
        Request *request = data->request;

        object->turning = 1;
        if (request->target->kind->hash == 0x66FEF848) {
            unsigned int count = request->target->group->count;
            unsigned int index;

            if (count)
                index = rand() % (int)count;
            else
                index = 0;
            data->tie = request->target->group->members[index];
            if (IsInactive(data->tie)) {
                unsigned int i;
                int reverse;

                if (count == 1) {
                    func_166550(object);
                    return;
                }
                reverse = RandomBool();
                for (i = 0; i < count; i++) {
                    if (reverse)
                        index = FromEnd(count, i + 1);
                    else
                        index = i;
                    data->tie = request->target->group->members[index];
                    if (data->tie->active)
                        break;
                }
                if (i == count) {
                    func_166550(object);
                    return;
                }
            }
            if (func_1684E0(object, data))
                func_168528(object, data, &data->goal, data->tie);
        } else {
            data->tie = 0;
            Copy(&data->goal, &request->target->position);
        }
        Copy(&data->direction, &object->forward);
        data->distance = Distance(&data->request->anchor->position, &object->position);
        break;
    }
    case 5:
        Copy(&data->goal, current->node->point);
        data->flag_111 = 1;
        break;
    case 6:
        object->turning = 0;
        data->tie = 0;
        Copy(&data->direction, &object->forward);
        data->distance = Distance(&data->request->anchor->position, &object->position);
        break;
    case 7: {
        Request *request = data->request;

        Copy(&data->direction, &D_0022CB78);
        object->speed = data->value_BC = data->value_C0 = 0.0f;
        object->turning = 0;
        object->flags.bit_10 = 0;
        object->flags.bit_5 = 0;
        object->flags.bit_4 = 0;
        object->flags.bit_18 = 1;
        D_0021B9D8.value++;
        if (request->keep_moving) {
            Copy(&data->direction, &object->forward);
            object->turning = 1;
            object->speed = 0.95f;
        }
        break;
    }
    case 8:
        object->flags.bit_5 = 0;
        object->flags.bit_4 = 0;
        object->flags.bit_18 = 1;
        data->flag_112 = 0;
        break;
    case 9:
        Copy(&data->direction, &D_0022CB58);
        data->value_BC = 0.0f;
        data->value_C0 = 0.0f;
        break;
    }
    object->state = state;
}
