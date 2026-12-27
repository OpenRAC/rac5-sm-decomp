/* RAC5 role
 * Symbol: func_0688D8
 * Name: UpdateGrappleRope
 * Kind: descriptive
 * Subsystem: Player / Grapple
 * Confidence: high
 * Behavior: Update callback of the grapple gadget while its rope flies to
 *   the target. It moves the end of the rope closer to the target with an
 *   eased step. When the rope arrives it starts the pull animation and
 *   prepares either a straight pull or a swing, with the speed taken from the
 *   distance. When the player lets go of the button before that it stops the
 *   rope. Once for each frame it draws the rope as a chain of segments that
 *   scroll along the line, and a glow at its end.
 * Evidence: LEVEL_01_065BB0.c and LEVEL_01_0679E0.c set this function as the
 *   update callback of the object at 0x5A4 of the player. func_0E8CC0 draws
 *   one beam segment, func_0E0AE8 one glow and func_04F430 starts an
 *   animation. The type key 0x4B6F098C is compared but its name is not known.
 *   Which of the two modes at 0xB78 is the swing follows from the horizontal
 *   step that only mode 4 stores.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x068A50
 */

/* LEVEL_04.REL:0x068A50 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct Player;

struct ObjectType {
    char pad_00[0x24];
    unsigned int key;
};

struct TargetInfo {
    char pad_00[0x1D];
    unsigned char swings;
};

struct Callbacks {
    char pad_00[0xDC];
    void (*update)(void *object);
    char pad_E0[4];
    Player *player;
};

struct Object {
    Matrix transform;
    ObjectType *type;
    char pad_44[4];
    Callbacks *callbacks;
    char pad_4C[8];
    TargetInfo *info;
};

struct Input {
    char pad_00[0x14];
    unsigned int held;
    char pad_18[0x28];
};

struct Player {
    Matrix transform;
    char pad_040[0x80];
    Input input;
    short animation;
    char pad_102[6];
    unsigned short motion_state;
    unsigned short next_state;
    char pad_10C[0x498];
    Object *rope;
    char pad_5A8[0x3B8];
    unsigned long flags;
    char pad_968[0x38];
    int gadget;
    char pad_9A4[0x29];
    unsigned char gadget_active;
    char pad_9CE[0x1AA];
    int pull_mode;
    int pull_step;
    float pull_speed;
    float pull_distance;
    int pull_timer;
    Object *target;
    float reach;
    float scroll;
    Vec4 pull_start;
    Vec3 swing;
    char pad_BB4[0x15];
    unsigned char released;
    char pad_BCA;
    unsigned char drawn;
};

struct Beam;

struct GameState {
    char pad_00[0x24];
    int mode;
};

extern GameState *D_0020D12C;
extern Vec4 D_0020DEE0;
extern int D_0020DEF0;
extern int D_0020DEF4;
extern Vec4 D_002317F8;

extern "C" float sqrtf(float x);
extern "C" Matrix *func_000FD0(void);
extern "C" int func_0237B8(Player *player);
extern "C" int func_03DD60(Player *player);
extern "C" int func_04F430(Player *player, unsigned int index, float blend, int first, int second, float rate);
extern "C" void func_0E0AE8(int kind, const Vec4 *position, const Vec4 *axis, float turn, float size, unsigned int color, unsigned int other_color, float spin, float growth, float life, void *matrix, int mode, int tag);
extern "C" void func_0E2BE8(int type, float scale, float pitch, unsigned int color, Object *parent, const Vec4 *offset, float speed, unsigned int *colors, float a, float b);
extern "C" Beam *func_0E8CC0(unsigned char group, const Vec4 *from, const Vec4 *to, const Vec4 *drift, float width, unsigned int start_color, unsigned int end_color, float life, unsigned char fade_start, unsigned char fade_end, int count, int kind, unsigned char flag, unsigned char first);
extern "C" void func_1322E0(Vec4 *out, const Matrix *matrix, const Vec4 *point);
extern "C" void func_187B90(Object *target);

template <class T> inline const T &Min(const T &a, const T &b)
{
    return a < b ? a : b;
}

inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

template <class T> inline void Subtract(T *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

inline void Scale(Vec4 *out, float scale, const Vec4 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

inline void AddScaled(Vec4 *out, const Vec4 *a, float scale, const Vec4 *b)
{
    out->x = scale * b->x + a->x;
    out->y = scale * b->y + a->y;
    out->z = scale * b->z + a->z;
}

template <class T> inline float Dot(const T *a, const T *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

template <class T> inline float Length(const T *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

inline float Distance(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    float square = x * x + y * y + z * z;

    return sqrtf(square);
}

template <class T> inline void SetLength(T *v, float length)
{
    float square = Dot(v, v);

    if (!(square < 2.3841858e-07f)) {
        float scale = length / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

inline float Ease(const float &a, const float &b, float t)
{
    if (t <= 0.0001f)
        return a;
    if (t >= 0.999f)
        return b;

    float square = t * t;
    float weight = square * -2.0f * t + square * 3.0f;

    return (b - a) * weight + a;
}

inline void Ease(Vec4 *out, const Vec4 *a, const Vec4 *b, float t)
{
    out->x = Ease(a->x, b->x, t);
    out->y = Ease(a->y, b->y, t);
    out->z = Ease(a->z, b->z, t);
}

inline bool IsGadgetReady(const Player *player)
{
    return player->gadget_active && player->gadget != 1;
}

inline unsigned int GetHeld(const Input *input)
{
    if (D_0020D12C->mode == 2)
        return input->held & 0x2200;
    return input->held & 0x2000;
}

extern "C" void func_0688D8(Object *object)
{
    Player *player = object->callbacks->player;

    if (player->target == 0 || object->type->key != 0x4B6F098C || func_03DD60(player))
        return;
    player->reach = Min(player->reach + 0.24f, 1.0f);
    if (player->animation != 0x25 && player->motion_state == 999) {
        if (player->reach >= 1.0f) {
            player->animation = 0x25;
            player->released = 0;
            func_04F430(player, 0x3B, 0.1f, 0, 1, 0.0f);
            func_187B90(player->target);
            player->pull_distance = Distance(&player->target->transform.position, &player->transform.position);
            if (player->target->info->swings) {
                player->pull_mode = 4;
                Subtract(&player->swing, &player->target->transform.position, &player->transform.position);
                player->swing.y = 0.0f;
                SetLength(&player->swing, 0.12f);
            } else {
                player->pull_mode = 3;
                player->pull_distance -= 1.0f;
                Copy(&player->pull_start, &player->transform.position);
            }
            player->pull_timer = 0;
            player->pull_step = 0;
            if (player->pull_distance > 3.0f)
                player->pull_speed = 0.48f / (player->pull_distance - 3.0f);
            else
                player->pull_speed = 1.0f;
        } else {
            Input *input = &player->input;

            if (input != 0) {
                int button = func_0237B8(player);

                if (!(player->rope != 0 && (player->flags & (1UL << 37)) != 0 && IsGadgetReady(player) && button == 7 && GetHeld(input))) {
                    player->rope->callbacks->update = 0;
                    player->rope->callbacks->player = player;
                    player->motion_state = 0;
                    player->next_state = 0;
                    return;
                }
            }
        }
    }
    if (player->drawn)
        return;
    player->drawn = 1;
    func_0E2BE8(D_0020DEF4, 0.25f, (0.005f * STEP), 0xFF30FFFF, object, &D_0020DEE0, 1.6666999f, 0, 0.0f, 0.0f);
    func_0E2BE8(D_0020DEF0, 0.5f, (0.005f * STEP), 0xFF00FF00, object, &D_0020DEE0, 1.6666999f, 0, 0.0f, 0.0f);

    Vec4 start;
    Vec4 end;
    Vec4 line;
    float length;
    unsigned int count;

    func_1322E0(&start, &object->transform, &D_0020DEE0);
    Ease(&end, &start, &player->target->transform.position, player->reach);
    Subtract(&line, &end, &start);
    length = Length(&line);
    count = (int)(length / 0.4f);
    if (__builtin_fabsf(length) < 0.0001f)
        return;

    Vec4 step;
    Vec4 from;
    Vec4 to;
    unsigned int i;

    Scale(&step, 0.4f / length, &line);
    Copy(&from, &start);
    AddScaled(&from, &start, player->scroll, &step);
    Add(&to, &from, &step);
    for (i = 0; i < count; i++) {
        if (i == count - 1)
            Copy(&to, &end);
        func_0E8CC0(1, &start, &to, &D_002317F8, 0.4f, i == 0 ? 0x0000FF00 : 0x4000FF00, 0x4000FF00, 1.0f, 0, 0, 3, 13, 1, 0);
        func_0E8CC0(0, &start, &to, &D_002317F8, 0.05f, 0xFF40FFFF, 0xFF40FFFF, 1.0f, 0, 0, 1, 12, 1, 0);
        Copy(&start, &to);
        Add(&to, &to, &step);
    }

    Vec4 toward;

    Subtract(&toward, &func_000FD0()->position, &start);
    SetLength(&toward, 0.3f);
    Add(&start, &start, &toward);
    func_0E0AE8(1, &start, &D_002317F8, 0.0f, 1.0f, 0xFF30FFFF, 0xFF30FFFF, 0.07f, 0.0f, (0.005f * STEP), 0, 1, 10);
    func_0E0AE8(0, &start, &D_002317F8, 0.0f, 0.5f, 0xFF00FF00, 0xFF00FF00, 0.07f, 0.0f, (0.005f * STEP), 0, 1, 10);
    player->scroll += (0.15f * STEP);
    if (player->scroll > 1.0f)
        player->scroll -= 1.0f;
}
