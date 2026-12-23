/* RAC5 role
 * Symbol: func_053E68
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
 * Evidence: func_0536C0 looks for the object to hold, func_053BC0 checks the
 *   stick direction, func_134F48 builds a rotation around the axis D_00261B08
 *   and func_0011D8 returns the camera matrix. The spring on the speed fields
 *   is the same as in the accepted func_04DA50. That the object is a crank is
 *   inferred from the motion; the two class hashes tested in the last step are
 *   not named.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x053E68; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x053E68 */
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
extern float D_00237E1C;
extern float D_0023D654;
extern float D_0023D658;
extern float D_0023D65C;
extern float D_0023D660;
extern Matrix D_00261A40;
extern Vec4 D_00261B08;

extern float sqrtf(float x);
extern Matrix *func_0011D8(void);
extern void func_040F08(Hero *hero);
extern void func_0415D0(Hero *hero, float a, float b, float c);
extern float func_04DA50(Hero *hero);
extern int func_0536C0(Hero *hero);
extern float func_053BC0(Hero *hero);
extern int func_053E30(Hero *hero, unsigned int buttons);
extern float func_084998(char *animator, unsigned int animation);
extern float func_084A18(char *animator);
extern int func_084A40(char *animator, int channel);
extern void func_134F48(Matrix *m, float x, float y, float z, float angle);
extern void func_137390(Vec4 *out, Matrix *m, Vec4 *v);
extern void func_1472E8(Object *object);
extern void func_1472E0(Object *object, int mode);
void func_053E68(Hero *hero);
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
    int steps = (int)(D_00237E1C * 59.998802f);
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

void func_053E68(Hero *hero)
{
    Pad *input = &hero->input;

    func_0415D0(hero, 0.1f, 0.2f, 10000.0f);
    if (hero->held == 0 && func_0536C0(hero) == 0)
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
        Cross(&side, &toward, &D_00261B08);
        NormalizeTo(&hero->aim, &side);
        ScaleToLength(&offset, &toward, D_0023D658);
        Subtract(&grip, &hero->held->matrix.position, &offset);
        duration = func_084998(hero->animator, hero->animation);
        time = func_084A18(hero->animator);
        fraction = time / duration;
        if (fraction > 1.0f)
            fraction = 1.0f;
        hero->turn_stiffness = 0.15f;
        hero->speed_target = 0.050000004f;
        hero->stick = 1.0f;
        hero->matrix.position.x = Lerp(hero->start.x, grip.x, fraction);
        hero->matrix.position.y = Lerp(hero->start.y, grip.y, fraction);
        hero->matrix.position.z = Lerp(hero->start.z, grip.z, fraction);
        func_04DA50(hero);
        UpdateSpeed(hero);
        if (func_084A40(hero->animator, 0) != 0)
            hero->next_step = 2;
        break;
    }
    case 2:
        if (func_053E30(hero, input->buttons) == 0) {
            func_053BC0(hero);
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

        if (func_053E30(hero, input->buttons) != 0)
            break;
        func_134F48(&turn, D_00261B08.x, D_00261B08.y, D_00261B08.z, D_0023D654 * 3.1415927f / 180.0f);
        hero->elapsed += 0.033333335f;
        func_137390(&hero->aim, &turn, &hero->heading);
        hero->stick = 1.0f;
        hero->speed_target = 0.050000004f;
        func_04DA50(hero);
        UpdateSpeed(hero);
        Cross(&side, &D_00261B08, &hero->heading);
        Normalize(&side);
        Scale(&offset, D_0023D658, &side);
        Subtract(&hero->matrix.position, &hero->held->matrix.position, &offset);
        Copy(&hero->held->matrix.forward, &hero->heading);
        Copy(&hero->held->matrix.up, &D_00261B08);
        Copy(&hero->held->matrix.right, &side);
        func_053BC0(hero);
        if (hero->turning == 0) {
            hero->next_step = 2;
        } else if (hero->elapsed > D_0023D65C) {
            hero->next_step = 5;
            hero->progress = 1.0f;
            return;
        } else if (hero->elapsed > D_0023D660) {
            Matrix *camera;

            func_040F08(hero);
            camera = func_0011D8() ? func_0011D8() : &D_00261A40;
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
            func_1472E8(held);
        else if (held->info->type == 0x8EFF9FA6)
            func_1472E0(held, 0);
        hero->progress = 1.0f;
        return;
    }
    }
    hero->progress = hero->elapsed / D_0023D65C;
}
