/* USA LEVEL_15 and LEVEL_21 at 0x10C598. Measured 2 December 2026.
 * gnu-ee-trial, gnu-ee-trial assembler, -quiet -O2 -G0.
 * Linked 752 of 788 bytes at each placement.
 * 186 differing words, first at +0x0.
 * Reopen after the following review.
 * Recover the local vector frame and compare the ordered sound guards after
 * the frame and first square-root call agree.
 */

/* Sets the entry state and orientation, then starts the two sounds whose
 * positions fall inside the listener's respective distance limits. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
} Mat3;

struct QueueSlot {
    int key;
    float progress;
    float step;
    char data[0x4C];
};

struct Q {
    struct QueueSlot slot[3];
    unsigned int first;
    unsigned int count;
};

struct Voice;
struct SpatialSound;
struct Path;
struct Dest {
    char pad00[0x88];
    Vec3 previous;
    Vec3 current;
    int active;
    int state;
    int pending;
};

typedef struct {
    char pad00[8];
    int state;
    Vec3 offset;
    Vec3 up;
    Vec3 right;
    char pad30[4];
    struct Voice *voice;
    char pad38[0xC];
    Vec3 heading;
    char pad50[0x74];
    Vec3 position;
    char padD0[4];
    struct Q queue;
    char pad1E4[0x18];
    Vec3 previousPosition;
    char pad208[0x28];
    struct Path *path;
    char pad234[0x74];
    float scale;
    char pad2AC[0x8C];
    struct Dest pathState;
} Object;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    struct SpatialSound *sound;
    char pad04[0xC];
    float maxDistanceSquared;
} SoundSlot;

typedef struct {
    char pad00[8];
    float f08;
    float f0C;
    float f10;
    char pad14[0x14];
    float f28;
} SoundParams;

extern Mat3 D_002F3D68;
extern Listener D_00177D78;
extern SoundSlot D_002F2FE0[];
extern SoundParams D_0015D5C8[];
extern char D_002EFA20[];

extern float sqrtf(float);
extern void func_0FD0E0(void *matrix);
extern char *func_0FCE88(struct Q *queue, int key, float step);
extern void func_10B2B8(Mat3 *out, Vec3 *heading);
extern void func_10B220(Vec3 *out, Vec3 *in, struct Path *path);
extern void func_11F3E8(struct Dest *dest, int context, Vec3 *source);
extern struct Voice *func_12B2C0(int index, SoundSlot *slot, Vec3 *position,
                                 struct Voice **out, float f0C,
                                 float f10, float f28, float f08);

static __inline__ float distanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return x * x + y * y + z * z;
}

void func_10C598(Object *obj)
{
    Vec3 direction;
    Mat3 basis;
    Vec3 pathInput;
    Vec3 pathPosition;
    struct Path *path;
    float lengthSquared;

    obj->state = 0;
    path = obj->path;
    obj->offset.x = obj->position.x - obj->previousPosition.x;
    obj->offset.y = obj->position.y - obj->previousPosition.y;
    obj->offset.z = obj->position.z - obj->previousPosition.z;
    func_0FCE88(&obj->queue, (int)func_0FD0E0, 0.095238097f);
    obj->scale = 1.0f;

    lengthSquared = obj->heading.x * obj->heading.x
                  + obj->heading.y * obj->heading.y
                  + obj->heading.z * obj->heading.z;
    if (lengthSquared < 0.0000002384185791015625f) {
        direction = D_002F3D68.axis[1];
    } else {
        float inv = 1.0f / sqrtf(lengthSquared);
        direction.x = inv * obj->heading.x;
        direction.y = inv * obj->heading.y;
        direction.z = inv * obj->heading.z;
    }
    func_10B2B8(&basis, &direction);
    obj->up = basis.axis[1];
    obj->right = basis.axis[0];

    pathInput.x = obj->position.x - obj->offset.x;
    pathInput.y = obj->position.y - obj->offset.y;
    pathInput.z = obj->position.z - obj->offset.z;
    func_10B220(&pathPosition, &pathInput, path);
    func_11F3E8(&obj->pathState, (int)D_002EFA20, &pathPosition);

    if (!(D_002F2FE0[22].maxDistanceSquared
          < distanceSquared(&D_00177D78.position, &obj->position))) {
        SoundParams *params = &D_0015D5C8[22];
        func_12B2C0(22, &D_002F2FE0[22], &obj->position, 0,
                    params->f0C, params->f10, params->f28, params->f08);
    }
    obj->voice = 0;
    if (!(D_002F2FE0[38].maxDistanceSquared
          < distanceSquared(&D_00177D78.position, &pathPosition))) {
        SoundParams *params = &D_0015D5C8[38];
        func_12B2C0(38, &D_002F2FE0[38], &pathPosition, &obj->voice,
                    params->f0C, params->f10, params->f28, params->f08);
    }
}
