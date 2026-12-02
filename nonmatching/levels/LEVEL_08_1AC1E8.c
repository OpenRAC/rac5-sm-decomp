/* USA LEVEL_08:0x1AC1E8, 844-byte body.
 * pinned, gnu-ee-trial, -O2 -G0. 844 bytes, 111 differing words,
 * first difference +0x28.
 * Reopen: Recover the state layout and original shared low-half relocation
 * scheduling around all three 64-byte matrix copies.
 */
typedef struct {
    float values[16];
} Matrix;

typedef struct Object Object;
typedef struct {
    Object *entries[5];
    Matrix *matrix;
    void *trigger;
    Object *linked;
} Scene;

struct Object {
    unsigned char padding00[0x45];
    unsigned char stage;
    unsigned char padding46[0x0E];
    Scene *scene;
    unsigned char padding58[0x0C];
    unsigned int flags;
};

extern unsigned char D_002843D0[];
extern unsigned char D_00237F8E;
extern Matrix D_0027EE78;
extern char D_00001370[];
extern int func_08C780(void *trigger, const void *position);
extern void func_08FE38(unsigned int mask);
extern void func_084AC8(Object *object, float time, unsigned int index);
extern void func_0010F0(int index, int update, int matrix);
extern int func_084A40(Object *object, int flag);
extern void func_084C98(Object *object, unsigned int index, float x, int a, int b, float y);
extern void func_1F4728(Object *object);
extern void func_001138(int index);
extern void func_0845F8(Object *object, int notify);

void func_1AC1E8(Object *object)
{
    Scene *scene = object->scene;
    unsigned int index;

    switch (object->stage) {
    case 0:
        if (func_08C780(scene->trigger, D_002843D0 + 0x30)) {
            func_08FE38(0x200);
            object->stage = 1;
            func_084AC8(object, 0.0f, 3);
            scene->linked->flags &= ~0x800u;
            object->flags &= ~0x20u;
            func_0010F0(0, (int)D_00001370, (int)scene->matrix);
            D_00237F8E = 1;
            D_0027EE78 = *scene->matrix;
        }
        break;
    case 1:
        if (func_084A40(object, 0)) {
            object->stage = 2;
            func_084C98(object, 5, 0.15f, 0, 1, 0.0f);
            for (index = 0; index < 5; index++)
                func_1F4728(scene->entries[index]);
        }
        D_00237F8E = 1;
        D_0027EE78 = *scene->matrix;
        break;
    case 2:
        D_00237F8E = 1;
        D_0027EE78 = *scene->matrix;
        if (func_084A40(object, 0)) {
            func_001138(0);
            func_08FE38(2);
            D_00237F8E = 0;
            func_0845F8(object, 1);
        }
        break;
    }
}
