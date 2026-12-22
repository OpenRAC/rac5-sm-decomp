/* RAC5 role
 * Symbol: func_1A6728
 * Name: UpdatePsychicHands
 * Kind: descriptive
 * Subsystem: Boss / Psychic hands
 * Confidence: high
 * Behavior: Per-frame update of the pair of hands. It keeps the opacity at
 *   or below one, writes the tint, raises a shared counter by 3 up to 200 and
 *   then acts on the animation state. In the clap state it waits, then creates
 *   an effect one unit above the hands, plays a sound and hits nearby objects
 *   each frame until the animation ends and the object is removed. In the two
 *   single-hand states it waits, plays a sound and then runs the hit test of
 *   one hand. When the light flag is set it adds a green point light in front
 *   of each hand.
 * Evidence: The body is PsychicHands::update in the class table. func_07D0E8
 *   reports the end of an animation, func_07CCA0 removes the object,
 *   func_081000 starts a sound, func_1BBA10 creates the effect and func_1A7220
 *   calls the hit handler of nearby objects. func_08D080 is the copy of the
 *   point light function at LEVEL_01 0x08CD10. The purpose of the counter
 *   D_00211940 is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A6728; one complete USA placement
 */

/* LEVEL_10.REL:0x1A6728 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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

typedef struct Object Object;

typedef struct {
    Object *target;
    Matrix left_hand;
    Matrix right_hand;
    float angle;
    float alpha;
    float height;
    unsigned char lit;
} State;

struct Object {
    Matrix matrix;
    char pad_40[5];
    unsigned char state;
    unsigned char phase;
    char pad_47[0x11];
    State *data;
    char pad_5C[0xC];
    int color;
    char pad_6C[4];
    float timer;
};

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    unsigned int level;
} Glow;

typedef struct Settings Settings;
typedef struct Voice Voice;

extern Glow D_00211940;
extern Vec4 D_00220E08;
extern Vec3 D_0022EFB8;
extern Settings D_0022EFD8;
extern Sound *D_003A02E4;
extern Sound *D_003A02FC;

extern int func_07D0E8(Object *object, int layer);
extern void func_07CCA0(Object *object, int notify);
extern void func_081000(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority,
                        int b0, float volume, float pitch, float near, float far);
extern void func_08D080(const Vec3 *position, unsigned int color, float size);
extern void func_123D68(Vec3 *out, const Matrix *m, const Vec3 *v);
extern void func_1A6E30(Object *object, int mode);
extern void func_1A7220(Object *object);
extern void func_1A7370(Object *object, int left);
extern void *func_1BBA10(const Matrix *transform, Settings *settings);

static __inline__ void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Play(Object *object, Sound *sound)
{
    if (sound != 0)
        func_081000(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void LightHand(const Matrix *hand, float size)
{
    Vec3 point;

    func_123D68(&point, hand, &D_0022EFB8);
    func_08D080(&point, 0xFF40FF40, size);
}

void func_1A6728(Object *object)
{
    State *data = object->data;

    data->alpha += 0.0f;
    if (data->alpha >= 1.0f)
        data->alpha = 1.0f;
    object->color = ((int)(data->alpha * 255.0f) << 24) | 0x40FF40;
    D_00211940.level += 3;
    if (D_00211940.level > 200)
        D_00211940.level = 200;
    switch (object->state) {
    case 0:
    case 2:
        func_1A6E30(object, 0);
        break;
    case 1:
        if (func_07D0E8(object, 0)) {
            func_07CCA0(object, 1);
            return;
        }
        if (object->phase == 0) {
            func_1A6E30(object, 0);
            object->timer -= 1.0f;
            if (object->timer <= 0.0f) {
                object->phase = 1;
                object->timer = 8.0f;
            }
        } else {
            if (object->phase == 1) {
                object->timer -= 1.0f;
                if (object->timer <= 0.0f) {
                    Matrix matrix;

                    Copy(&matrix.forward, &object->matrix.forward);
                    Copy(&matrix.right, &D_00220E08);
                    Cross(&matrix.up, &matrix.forward, &matrix.right);
                    matrix.up.w = 0.0f;
                    Copy(&matrix.position, &object->matrix.position);
                    matrix.position.y += 1.0f;
                    func_1BBA10(&matrix, &D_0022EFD8);
                    Play(object, D_003A02E4);
                    object->phase = 2;
                }
            }
            func_1A7220(object);
        }
        break;
    case 3:
        if (func_07D0E8(object, 0)) {
            func_07CCA0(object, 1);
            return;
        }
        func_1A6E30(object, 1);
        if (object->phase == 0) {
            object->timer -= 1.0f;
            if (object->timer <= 0.0f) {
                Play(object, D_003A02FC);
                object->phase = 1;
            }
        } else {
            func_1A7370(object, 1);
        }
        break;
    case 4:
        if (func_07D0E8(object, 0)) {
            func_07CCA0(object, 1);
            return;
        }
        func_1A6E30(object, 2);
        if (object->phase == 0) {
            object->timer -= 1.0f;
            if (object->timer <= 0.0f) {
                Play(object, D_003A02FC);
                object->phase = 1;
            }
        } else {
            func_1A7370(object, 0);
        }
        break;
    }
    if (data->lit) {
        float size = 5.0f;

        LightHand(&data->left_hand, size);
        LightHand(&data->right_hand, size);
    }
}
