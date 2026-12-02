/* USA LEVEL_04.REL body at 0x1DCDF0. Retained C reconstruction.
 * Linked using the gnu-ee-trial-divpad compiler route and GNU EE as.
 * 580 of 596 bytes, 137 differing words.
 * First differing word at +0x8 in the representative placement.
 * Recover the scalar-vector normalization and paired local addresses.
 */
typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[0x28];
    float duration;
} AnimConfig;

typedef struct {
    char unknown_00[4];
    AnimConfig *config;
} Animation;

typedef struct {
    char unknown_00[8];
    float speed;
    char unknown_0c[0xC];
    Animation *animation;
} AnimState;

typedef struct {
    Object *selected;
    Object *children[2];
    char unknown_0c[0xA8];
    unsigned int wb4;
    char unknown_b8[8];
    float fc0;
    float fc4;
    float fc8;
    char unknown_cc[0x1C];
    Vec3 normal;
    char unknown_f4[4];
    unsigned int wf8;
    unsigned int wfc;
    char unknown_100[0xC];
    unsigned char mode;
} State;

struct Object {
    char unknown_00[0x20];
    Vec3 forward;
    char unknown_2c[4];
    Vec3 position;
    char unknown_3c[9];
    unsigned char kind;
    char unknown_46[2];
    AnimState *anim;
    char unknown_4c[0xC];
    State *state;
    char unknown_5c[8];
    unsigned int flags;
};

extern float sqrtf(float);
extern void func_080188(Object *o, unsigned int index, float blend, int mode, int repeat, float offset);
extern void func_163018(char *obj, unsigned char kind, int flag);
extern void func_034750(char *object, int vector, float value);

void func_1DCDF0(Object *object, Object *selected, const Vec3 *from, const char *unused, float duration)
{
    State *state = object->state;
    Vec3 *normal = &state->normal;
    AnimState *anim;

    if (selected == state->selected) {
        normal->x = object->forward.x;
        normal->y = object->forward.y;
        normal->z = object->forward.z;
    } else {
        float length;
        normal->x = from->x - object->position.x;
        normal->z = from->z - object->position.z;
        length = normal->x * normal->x + normal->z * normal->z;
        if (length < 0.0000002384185791015625f) {
            normal->x = object->forward.x;
            normal->z = object->forward.z;
        } else {
            float inv = 1.0f / sqrtf(length);
            normal->x *= inv;
            normal->z *= inv;
        }
    }

    state->wf8 = 0;
    state->wfc = 0;
    state->wb4 = 0;
    state->fc4 = -normal->x;
    state->mode = 5;
    state->fc0 = 1.0f / 6.0f;
    state->fc8 = -normal->z;
    func_080188(object, 5, 0.15f, 0, 1, 0.0f);
    anim = object->anim;
    anim->speed = anim->animation->config->duration / duration;

    if (state->selected != 0) {
        if (state->selected->flags & 6) {
            Object *child = state->children[0];
            state->selected = 0;
            func_163018((char *)child, child->kind, 1);
            child = state->children[1];
            func_163018((char *)child, child->kind, 1);
        } else {
            Vec3 step;
            const float scale = 0.10000000894069672f;
            step.x = normal->x * scale;
            step.y = normal->y * scale;
            step.z = normal->z * scale;
            func_034750((char *)object, (int)&step, 0.0f);
        }
    } else {
        Object *child = state->children[0];
        func_163018((char *)child, child->kind, 1);
        child = state->children[1];
        func_163018((char *)child, child->kind, 1);
    }
}
