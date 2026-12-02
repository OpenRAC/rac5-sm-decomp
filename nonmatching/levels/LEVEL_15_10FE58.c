/*
 * Initializes the per-record heights and blend state and queues a ring action
 * when needed.
 *
 * USA LEVEL_15 and LEVEL_21 at 0x10FE58. pinned with gnu-ee-trial (-quiet -O2
 * -G0 -mno-check-zero-division) linked 288 of 288 body bytes at each
 * placement, with 20 differing words and the first at +0x4.
 *
 * Reopen with a recovered dispatch site and a C loop shape that explains the
 * descending counter and the ring key's separate address lifetime.
 */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    int key;
    char data[0x58 - 4];
} RingSlot;

typedef struct Q {
    RingSlot slot[3];
    unsigned int oldest;
    unsigned int count;
} Ring;

typedef struct {
    char pad_00[0x50];
    float base_height;
    float scale;
    int state;
    float blend[8];
} Settings;

typedef struct {
    char pad_00[0x0C];
    float height[3];
    char pad_18[0xFC - 0x18];
    Ring ring;
    char pad_20C[0x244 - 0x20C];
    char state[0x30];
    char first[0x30];
    char second[0x30];
    Settings *settings;
    char pad_2D8[0x3B8 - 0x2D8];
    int finished;
} Obj;

extern const char ring_action[] __asm__("func_0FD140");
extern char *func_0FCE88(Ring *ring, int key, float step);
extern void func_0FD100(char *slot, char *data);
extern void func_0FE8D8(char *object, int *state, int enabled);
extern void func_0FE850(Vec3 *value, Vec3 *target, float step, float scale);

static __inline__ unsigned char IsNewest(Ring *ring, int key)
{
    if (ring->count == 0)
        return 0;
    return ring->slot[(ring->oldest + ring->count - 1) % 3].key == key;
}

void func_10FE58(Obj *object)
{
    Settings *settings = object->settings;
    float height = settings->base_height;
    unsigned int i;
    int action_key = (int)ring_action;

    for (i = 0; i < 3; ++i)
        object->height[i] = height + settings->blend[i * 3];

    if (!IsNewest(&object->ring, action_key))
        func_0FD100(func_0FCE88(&object->ring, action_key, 0.095238097f), (char *)settings + 0x7C);

    func_0FE8D8(object->state, &object->settings->state, 1);
    func_0FE850((Vec3 *)object->first, (Vec3 *)&object->settings->blend[2],
                settings->base_height, settings->scale);
    func_0FE850((Vec3 *)object->second, (Vec3 *)&object->settings->blend[5],
                settings->base_height, settings->scale);
    object->finished = 0;
}
