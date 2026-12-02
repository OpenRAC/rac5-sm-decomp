/* Retained reconstruction for LEVEL_01.REL [0x1DB1B0, 0x1DB488).
 *
 * The pinned SN link emitted 700 of 728 bytes. 178 words differ. First difference +0x0.
 *
 * Retail masks a1 to one byte. Mode 1 repeats its randomized action. Mode 7 unlinks through
 * the nonnull list link and the pose call supplies f12/f13.
 *
 * Recover the dispatcher's mode spelling and the case-7 link owner before retesting call
 * schedule. Shared bindings differ for matrix and pose calls.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Link Link;

struct Link {
    Link *previous;
    unsigned char pad04[0x10];
    Link *next;
};

typedef struct {
    unsigned char pad00[4];
    Link *previous;
    unsigned char pad08[0x10];
    Link *next;
    float direction_matrix[11];
    float rates[5];
    unsigned char pad5c[4];
    Vec3 destination;
    unsigned char pad6c[0x0c];
    float *relative_to;
    unsigned char pad7c[0x30];
    float inverse_transform[12];
} State;

typedef struct {
    float matrix[12];
    Vec3 position;
    unsigned char pad3c[9];
    unsigned char mode;
    unsigned char pad46[0x12];
    State *work;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned int handle;
} Object;

extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern void func_125BA0(Vec3 *, float *, float *);
extern void func_07CD28(Object *, unsigned int, float, int, int, float);
extern void func_126890(float *, float *, int);
extern void func_128118(float *, float *, float *);

#define CLEAR_RATES(work) \
    do { \
        (work)->rates[1] = 0.0f; \
        (work)->rates[2] = 0.0f; \
        (work)->rates[3] = 0.0f; \
        (work)->rates[4] = 0.0f; \
        (work)->rates[0] = 0.0f; \
    } while (0)

void func_1DB1B0(Object *object, unsigned char mode)
{
    State *work;
    unsigned int pose;

    if (object->mode == mode && mode != 1)
        return;
    work = object->work;
    switch (mode) {
    case 2: {
        float direction[2];
        float angle = (float)rand() * 4.656612873077393e-10f;
        angle = (angle + angle) * 3.14159274f;
        direction[0] = cosf(angle);
        direction[1] = sinf(angle);
        direction[1] *= 4.0f;
        direction[0] *= 4.0f;
        func_125BA0(&work->destination, work->direction_matrix, direction);
        work->destination.x += object->position.x;
        work->destination.y += object->position.y;
        work->destination.z += object->position.z;
        object->mode = mode;
        func_07CD28(object, 2, 0.1f, 0, 1, 0.0f);
        return;
    }
    case 7: {
        float inverse[16];
        object->mode = mode;
        object->handle = (unsigned int)-1;
        object->flags |= 0x40;
        if (work->next) {
            work->next->previous = work->previous;
            if (work->previous)
                work->previous->next = work->next;
            work->next = 0;
        }
        pose = (rand() >> 30) == 0;
        func_07CD28(object, pose, 0.1f, 0, 1, 0.0f);
        CLEAR_RATES(work);
        if (work->relative_to) {
            func_126890(inverse, work->relative_to, 0);
            func_128118(work->inverse_transform, object->matrix, inverse);
        }
        return;
    }
    case 3:
        object->mode = mode;
        pose = 3;
        break;
    case 1:
        object->mode = mode;
        pose = (rand() >> 30) == 0 ? mode : 0;
        break;
    default:
        object->mode = mode;
        return;
    }
    func_07CD28(object, pose, 0.1f, 0, 1, 0.0f);
    CLEAR_RATES(work);
    if (work->relative_to) {
        float inverse[16];
        func_126890(inverse, work->relative_to, 0);
        func_128118(work->inverse_transform, object->matrix, inverse);
    }
}
