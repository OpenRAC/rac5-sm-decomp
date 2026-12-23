/* RAC5 role
 * Symbol: func_04B400
 * Name: UpdateHeldObjectTurn
 * Kind: descriptive
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Runs each frame while the hero turns an object he holds, such as
 *   a crank. The first step walks him to the grip point facing the object
 *   while the grab animation plays; the second waits for a stick push; the
 *   fourth rotates hero and object together by a fixed angle, eases his speed
 *   and counts the elapsed time; the fifth resets the pose and tells the
 *   object it is done. On return the progress field holds the elapsed share of
 *   the total time.
 * Evidence: func_04AC58 looks for the object to hold, func_04B158 checks the
 *   stick direction, func_11A320 builds a rotation around the axis D_00206D08
 *   and func_0011D8 returns the camera matrix. The spring on the speed fields
 *   is the same as in the accepted func_045070. That the object is a crank is
 *   inferred from the motion; the two class hashes tested in the last step are
 *   not named.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x04B400; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x04B400 */
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct ClassInfo {
    char pad_00[0x24];
    unsigned int type;
};

struct Object {
    Matrix matrix;
    ClassInfo *info;
};

struct Pad {
    char pad_00[0x18];
    unsigned int buttons;
};

struct Hero {
    Matrix matrix;
    char pad_40[0x80];
    Pad input;
    char pad_DC[0x26];
    unsigned short pose;
    char pad_104[4];
    unsigned short step;
    char pad_10A[0xF6];
    Vec4 heading;
    Vec4 aim;
    char pad_220[0x10];
    float turn_stiffness;
    char pad_234[8];
    float speed;
    float speed_target;
    float speed_rate;
    float speed_stiffness;
    float speed_damping;
    float speed_limit;
    char pad_254[0x18];
    float stick;
    char pad_270[0xFC];
    unsigned int animation;
    char pad_370[0x1CC];
    int next_step;
    Object *held;
    char pad_544[0xC];
    int turning;
    Vec4 start;
    float elapsed;
    float progress;
    char pad_56C[0x30];
    char *animator;
};

extern "C" {
extern float D_001DE19C;
extern float D_001E3694;
extern float D_001E3698;
extern float D_001E369C;
extern float D_001E36A0;
extern Matrix D_00206C40;
extern Vec4 D_00206D08;

extern float sqrtf(float x);
extern Matrix *func_0011D8(void);
extern void func_038528(Hero *hero);
extern void func_038BF0(Hero *hero, float a, float b, float c);
extern float func_045070(Hero *hero);
extern int func_04AC58(Hero *hero);
extern float func_04B158(Hero *hero);
extern int func_04B3C8(Hero *hero, unsigned int buttons);
extern float func_076608(char *animator, unsigned int animation);
extern float func_076688(char *animator);
extern int func_0766B0(char *animator, int channel);
extern void func_11A320(Matrix *m, float x, float y, float z, float angle);
extern void func_11C610(Vec4 *out, Matrix *m, Vec4 *v);
extern void func_12C4E0(Object *object);
extern void func_12C4D8(Object *object, int mode);
void func_04B400(Hero *hero);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, float k, const Vec4 *v)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void NormalizeTo(Vec4 *out, const Vec4 *v)
{
    float square = LengthSquared(v);
    float k;

    if (square < 2.3841858e-07f)
        return;
    k = 1.0f / Sqrt(square);
    Scale(out, k, v);
}

static inline void Normalize(Vec4 *v)
{
    float square = LengthSquared(v);
    float k;

    if (square < 2.3841858e-07f)
        return;
    k = 1.0f / Sqrt(square);
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void ScaleToLength(Vec4 *out, const Vec4 *v, float length)
{
    float k = length / Sqrt(LengthSquared(v));

    Scale(out, k, v);
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline const int &Min(const int &a, const int &b)
{
    return a < b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_001DE19C * 59.998802f);
    int most = 2;
    int count = Min(steps, most);
    int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void UpdateSpeed(Hero *hero)
{
    Spring(&hero->speed, &hero->speed_rate, hero->speed_target, hero->speed_stiffness, hero->speed_damping, hero->speed_limit);
}

void func_04B400(Hero *hero)
{
    Pad *input = &hero->input;

    func_038BF0(hero, 0.1f, 0.2f, 10000.0f);
    if (hero->held == 0 && func_04AC58(hero) == 0)
        return;
    switch (hero->step) {
    case 1: {
        Vec4 toward;
        Vec4 side;
        Vec4 offset;
        Vec4 grip;
        float duration;
        float time;
        float fraction;

        Subtract(&toward, &hero->held->matrix.position, &hero->matrix.position);
        Cross(&side, &toward, &D_00206D08);
        NormalizeTo(&hero->aim, &side);
        ScaleToLength(&offset, &toward, D_001E3698);
        Subtract(&grip, &hero->held->matrix.position, &offset);
        duration = func_076608(hero->animator, hero->animation);
        time = func_076688(hero->animator);
        fraction = time / duration;
        if (fraction > 1.0f)
            fraction = 1.0f;
        hero->turn_stiffness = 0.15f;
        hero->speed_target = 0.050000004f;
        hero->stick = 1.0f;
        hero->matrix.position.x = Lerp(hero->start.x, grip.x, fraction);
        hero->matrix.position.y = Lerp(hero->start.y, grip.y, fraction);
        hero->matrix.position.z = Lerp(hero->start.z, grip.z, fraction);
        func_045070(hero);
        UpdateSpeed(hero);
        if (func_0766B0(hero->animator, 0) != 0)
            hero->next_step = 2;
        break;
    }
    case 2:
        if (func_04B3C8(hero, input->buttons) == 0) {
            func_04B158(hero);
            if (hero->turning != 0)
                hero->next_step = 4;
        }
        break;
    case 3:
        break;
    case 4: {
        Matrix turn;
        Vec4 side;
        Vec4 offset;

        if (func_04B3C8(hero, input->buttons) != 0)
            break;
        func_11A320(&turn, D_00206D08.x, D_00206D08.y, D_00206D08.z, D_001E3694 * 3.1415927f / 180.0f);
        hero->elapsed += 0.033333335f;
        func_11C610(&hero->aim, &turn, &hero->heading);
        hero->stick = 1.0f;
        hero->speed_target = 0.050000004f;
        func_045070(hero);
        UpdateSpeed(hero);
        Cross(&side, &D_00206D08, &hero->heading);
        Normalize(&side);
        Scale(&offset, D_001E3698, &side);
        Subtract(&hero->matrix.position, &hero->held->matrix.position, &offset);
        Copy(&hero->held->matrix.forward, &hero->heading);
        Copy(&hero->held->matrix.up, &D_00206D08);
        Copy(&hero->held->matrix.right, &side);
        func_04B158(hero);
        if (hero->turning == 0) {
            hero->next_step = 2;
        } else if (hero->elapsed > D_001E369C) {
            hero->next_step = 5;
            hero->progress = 1.0f;
            return;
        } else if (hero->elapsed > D_001E36A0) {
            Matrix *camera;

            func_038528(hero);
            camera = func_0011D8() ? func_0011D8() : &D_00206C40;
            if (Dot(&hero->heading, &camera->forward) < 0.0f)
                hero->elapsed -= 0.033333335f;
        }
        break;
    }
    case 5: {
        Object *held;

        hero->pose = 0;
        held = hero->held;
        if (held->info->type == 0xF7886906)
            func_12C4E0(held);
        else if (held->info->type == 0x8EFF9FA6)
            func_12C4D8(held, 0);
        hero->progress = 1.0f;
        return;
    }
    }
    hero->progress = hero->elapsed / D_001E369C;
}
