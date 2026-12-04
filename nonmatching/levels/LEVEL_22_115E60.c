/* USA REL comparison using gnu-ee-trial-divpad / gnu-ee-trial.
 * LEVEL_22.REL:115E60 564/572 B, 127 different words, first +0x8.
 * LEVEL_23.REL:13D218 564/572 B, 127 different words, first +0x8.
 * Retry when the following can be checked against retail.
 * Check mode dispatch lowering, live voice state addresses and the named square-root fallback placement.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float row[4][3];
} Matrix3;

typedef struct {
    float row[4][4];
} Matrix4;

typedef struct {
    float angleX, angleY;
} Settings;

typedef struct Voice Voice;
typedef struct Object Object;

typedef struct {
    char pad00[0x14];
    float ratio0, ratio1, ratio2, ratio3;
} Sound;

typedef struct {
    Matrix4 angleTransform;
    Matrix3 shapeTransform;
    Object *attached;
    char pad74[0x18];
    float forwardLength;
    float value90, value94, value98, value9C;
    char padA0[5];
    unsigned char startVoice;
    char padA6[2];
    Voice *voice;
} State;

struct Object {
    Matrix4 transform;
    char pad40[5];
    unsigned char mode;
    char pad46[0x0E];
    Settings *settings;
    State *state;
};

extern Sound *D_002E799C;
extern float sqrtf(float);
extern void func_0FCF78(int, Vec3 *, float);
extern void func_0FCD58(Matrix3 *, Matrix4 *);
extern void func_0FFB18(Matrix3 *, Matrix3 *, float, float, float);
extern Object *func_116B90(Object *);
extern void func_116588(char *, int, unsigned char);
extern void func_116D48(Object *);
extern void func_1161A8(Object *);
extern void func_116590(Object *);
extern void func_1160A0(Object *);
extern void func_0733A8(Object *, int, Voice **, int, int, int, unsigned char, int,
                       float, float, float, float);
extern void func_073510(char *);

void func_115E60(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;
    Matrix3 *shape;
    Vec3 *axis;
    float stepX, stepY;
    Sound *sound;

    switch (object->mode) {
    case 0:
        stepX = settings->angleX * 3.1415927f / 180.0f * 0.033333335f;
        stepY = settings->angleY * 3.1415927f / 180.0f * 0.033333335f;
        settings->angleX = stepX;
        settings->angleY = stepY;
        axis = (Vec3 *)object->transform.row[2];
        shape = &state->shapeTransform;
        func_0FCF78((int)&state->angleTransform, axis, stepX);
        func_0FCD58(shape, &object->transform);
        func_0FFB18(shape, shape, 10.0f, 10.0f, 10.0f);
        shape->row[3][0] = object->transform.row[3][0];
        shape->row[3][1] = object->transform.row[3][1];
        shape->row[3][2] = object->transform.row[3][2];
        state->forwardLength = sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
        state->attached = func_116B90(object);
        state->value9C = 0.0f;
        state->value90 = 0.0f;
        state->value94 = 0.0f;
        state->startVoice = 0;
        state->value98 = 0.0f;
        func_116588((char *)object, object->mode, 2);
        break;
    case 2:
        func_1161A8(object);
        if (state->startVoice) {
            func_116590(object);
            if (!state->voice) {
                sound = D_002E799C;
                if (sound)
                    func_0733A8(object, (int)sound, &state->voice, 0, 0, 0, 0, 1,
                                sound->ratio0, sound->ratio1, sound->ratio2, sound->ratio3);
            }
            state->startVoice = 0;
        } else if (state->voice) {
            func_073510((char *)state->voice);
        }
        func_1160A0(object);
        /* Fall through to rendering. */
    case 1:
        func_116D48(object);
        break;
    }
}
