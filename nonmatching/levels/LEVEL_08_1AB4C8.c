/* USA LEVEL_08:0x1AB4C8, 556-byte body.
 * pinned, gnu-ee-trial, -O2 -G0. 564 bytes, 140 differing words,
 * first difference +0x4.
 * Reopen: Recover the camera callback state dispatch and data-base
 * materialization while preserving the four stage paths and their field
 * writes.
 */
typedef struct Object Object;
typedef struct {
    Object *first;
    Object *second;
    Object *third;
    void *entryTrigger;
    float *transform;
    void *exitTrigger;
} Scene;

struct Object {
    unsigned char padding00[0x45];
    unsigned char stage;
    unsigned char padding46[0x0E];
    Scene *scene;
    unsigned char padding58[0x0C];
    unsigned int flags;
    unsigned char padding68[8];
    float remaining;
};

extern unsigned char D_002843D0[];
extern char D_001AB6F8[];
extern char D_00003028[];
extern int func_08C780(void *trigger, const void *position);
extern void func_0411A8(void *setting);
extern void func_1F8A18(Object *object);
extern void func_178460(Object *object, unsigned char value);
extern void func_001088(int index, int update, int context);
extern void func_08FE38(unsigned int mask);
extern void func_051010(void *target, const float *matrix);
extern void func_188B90(Object *object, int mode);
extern void func_1F8C18(Object *object);
extern void func_0038E8(float *vector, void *context, void *mode, float value);
extern void func_003718(int first, int second, float x, float y);
extern void func_027AA8(int index, unsigned char set, unsigned char clear);
extern void func_0845F8(Object *object, int notify);

void func_1AB4C8(Object *object)
{
    Scene *scene = object->scene;
    Object *first, *third;
    float *transform;

    switch (object->stage) {
    case 0:
        first = scene->first;
        third = scene->third;
        if (func_08C780(scene->entryTrigger, D_002843D0 + 0x30)) {
            func_0411A8(0);
            func_1F8A18(first);
            func_178460(third, 0);
            func_001088(0, (int)D_001AB6F8, (int)object);
            func_08FE38(0x200);
            object->stage = 1;
            object->remaining = 90.0f;
        }
        break;
    case 1:
        *(int *)scene->first->scene = 0;
        object->remaining -= 1.0f;
        if (object->remaining <= 0.0f) {
            func_051010(D_002843D0, scene->transform);
            if (scene->second->flags & 1)
                func_188B90(scene->second, 0);
            object->stage = 2;
            object->remaining = 30.0f;
        }
        break;
    case 2:
        object->remaining -= 1.0f;
        if (object->remaining <= 0.0f) {
            func_08FE38(2);
            transform = scene->transform;
            func_001088(0, (int)D_00003028, 0);
            func_0411A8((void *)1);
            first = scene->first;
            func_1F8C18(first);
            ((unsigned char *)first->scene)[0xC] = 1;
            func_0038E8(transform + 8, 0, (void *)3, 1.0f);
            func_003718(0, 3, 3.0f, 1.0f);
            object->stage = 3;
        }
        break;
    case 3:
        if (func_08C780(scene->exitTrigger, D_002843D0 + 0x30)) {
            func_027AA8(0x74, 1, 0xFF);
            func_0845F8(object, 1);
        }
        break;
    }
}
