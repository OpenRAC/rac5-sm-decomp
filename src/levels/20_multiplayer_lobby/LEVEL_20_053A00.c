/* RAC5 role
 * Symbol: func_053A00
 * Name: UpdateHookSwing
 * Kind: descriptive
 * Subsystem: Player / Grapple hook
 * Confidence: medium
 * Behavior: Runs the four steps of the player on a hook line. The first step
 *   fires the hook toward the anchor, turns the player to it, and when the
 *   shot animation is over stores the distance and picks a pull or a swing
 *   from a byte of the anchor. The second waits for the pull animation. The
 *   third moves the player along the line until three units before the anchor
 *   and then launches him. The fourth keeps him at rope length below the
 *   anchor: the length follows a damped spring, velocity gets gravity, damping
 *   and stick input, and the position is pushed back to the rope. Releasing
 *   the button launches or drops the player.
 * Evidence: The step is the halfword at +0x108, the anchor the pointer at
 *   +0xB8C, the rope length the float at +0xB84. func_052EA0 is installed as
 *   the callback of the hook model, func_053928 is the ground probe used at
 *   the end of the swing, and func_05EB58 and func_05EB30 read the animation.
 *   The button mask depends on the control layout word of D_00104194. The
 *   names of the launch speeds at +0x1B8, +0x23C and +0x240 are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x053A00; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x053A00 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 stick;
    int pad10;
    unsigned int buttons;
} Pad;

typedef struct Player Player;

typedef struct {
    char pad00[0xDC];
    void (*callback)(void *context);
    int padE0;
    Player *owner;
} HookModel;

typedef struct {
    char pad00[0x48];
    HookModel *model;
} Hook;

typedef struct {
    char pad00[0x14];
    float rope_length;
    char pad18[5];
    unsigned char swings;
} AnchorSettings;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x14];
    AnchorSettings *settings;
} Anchor;

typedef struct {
    char pad00[0x24];
    int layout;
} Controls;

struct Player {
    char pad000[0x30];
    Vec4 position;
    char pad040[0x80];
    Pad pad;
    char pad0D8[0x102 - 0xD8];
    unsigned short next_action;
    char pad104[4];
    unsigned short step;
    char pad10A[0x128 - 0x10A];
    float speed128;
    char pad12C[0x138 - 0x12C];
    float speed138;
    int pad13C;
    float limit140;
    char pad144[0x168 - 0x144];
    int airborne;
    char pad16C[0x1B8 - 0x16C];
    float jump;
    char pad1BC[0x210 - 0x1BC];
    Vec4 facing;
    char pad220[0x23C - 0x220];
    float speed23C;
    float speed240;
    float speed244;
    char pad248[0x270 - 0x248];
    float speed270;
    char pad274[0x29C - 0x274];
    float jump29C;
    char pad2A0[0x304 - 0x2A0];
    Vec4 heading;
    char pad314[0x59C - 0x314];
    void *animator;
    int pad5A0;
    Hook *hook;
    char pad5A8[0x9A0 - 0x5A8];
    int gadget;
    char pad9A4[0xB78 - 0x9A4];
    int phase;
    float progress;
    float rate;
    float length;
    float stretch;
    Anchor *anchor;
    float reachB90;
    int padB94;
    Vec4 start;
    Vec4 velocity;
    Vec4 push;
    unsigned char fired;
    unsigned char released;
    unsigned char pushed;
};

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

extern Controls *D_00104194;
extern Vec4 D_0012DDC8;
extern Matrix D_0012DD00;
extern struct {
    float top_speed;
} D_00137FB0;
extern float D_000FD40C;

extern float sqrtf(float x);
extern void func_032060(Player *player);
extern float func_05EB30(void *animator);
extern int func_05EB58(void *animator, int mode);
extern void func_0F7A70(void);
extern void func_0F7A58(void);
extern void func_0F7A68(void);
extern void func_052EA0(void *context);
extern Matrix *func_000D90(void);
extern int func_053928(Player *player, float *ground, Vec4 *normal);

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void MoveAlong(Vec4 *out, const Player *player, const Vec4 *to, float t)
{
    out->x = (to->x - player->start.x) * t + player->start.x;
    out->y = (to->y - player->start.y) * t + player->start.y;
    out->z = (to->z - player->start.z) * t + player->start.z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec4 *v)
{
    float square = Dot(v, v);

    return sqrtf(square);
}

static __inline__ float Distance(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    float square = x * x + y * y + z * z;

    return Sqrt(square);
}

static __inline__ void SetLength(Vec4 *v, float wanted)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = sqrtf(square);
    scale = wanted / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void WithLength(Vec4 *out, const Vec4 *v, float wanted)
{
    float length = Length(v);
    float scale = wanted / length;

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void ScaleBy(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ const float *Smaller(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ const int *SmallerInt(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void CheckRelease(Player *player, const Pad *pad)
{
    if (!((D_00104194->layout == 2 ? pad->buttons & 0x2200 : pad->buttons & 0x2000) && player->gadget == 16))
        player->released = 1;
}

static __inline__ Matrix *GetCamera(void)
{
    return func_000D90() ? func_000D90() : &D_0012DD00;
}

static __inline__ void FaceAnchor(Player *player)
{
    Sub(&player->facing, &player->anchor->position, &player->position);
    player->facing.y = 0.0f;
    Normalize(&player->facing);
}

static __inline__ void DropHook(Player *player)
{
    player->hook->model->callback = 0;
    ((void (*)(Hook *hook))func_0F7A68)(player->hook);
}

static __inline__ void Launch(Player *player, float speed)
{
    player->next_action = 0x40;
    player->speed240 = speed;
    player->speed23C = speed;
    player->limit140 = 10.000199317932129f;
    player->speed244 = 0.0f;
    player->speed128 = 0.0f;
    player->speed138 = 0.0f;
    Copy4(&player->heading, &D_0012DDC8);
}

static __inline__ int CountFrames(void)
{
    int frames = D_000FD40C * 59.998802185058594f;
    int most = 2;

    return *SmallerInt(&frames, &most);
}

static __inline__ void Spring(float *value, float *speed, float target, float pull, float drag, float limit)
{
    int steps = CountFrames();
    int i;

    for (i = 0; i < steps; i++) {
        *speed = (target - *value) * pull - *speed * drag;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

void func_053A00(Player *player)
{
    Pad *pad = &player->pad;
    Vec4 delta;
    Vec4 before;
    Vec4 push;
    Vec4 normal;

    func_032060(player);
    switch (player->step) {
    case 1: {
        float distance;

        if (func_05EB30(player->animator) >= 0.20000000298023224f) {
            if (!player->fired) {
                ((void (*)(Hook *hook))func_0F7A70)(player->hook);
                player->fired = 1;
            }
            player->hook->model->callback = func_052EA0;
            player->hook->model->owner = player;
        }
        FaceAnchor(player);
        CheckRelease(player, pad);
        if (func_05EB58(player->animator, 0) || player->reachB90 == 1.0f) {
            ((void (*)(Anchor *anchor))func_0F7A58)(player->anchor);
            if (player->released) {
                player->next_action = 0;
                player->airborne = 0;
                Copy4(&player->heading, &D_0012DDC8);
                DropHook(player);
                return;
            }
            distance = Distance(&player->anchor->position, &player->position);
            player->length = distance;
            if (player->anchor->settings->swings) {
                player->phase = 4;
                Sub(&player->velocity, &player->anchor->position, &player->position);
                player->velocity.y = 0.0f;
                SetLength(&player->velocity, 0.20000001788139343f);
                player->pushed = 1;
                WithLength(&player->push, &player->velocity, 0.00800000037997961f);
            } else {
                player->phase = 2;
                player->length = distance - 1.0f;
                Copy4(&player->start, &player->position);
            }
            player->stretch = 0.0f;
            player->progress = 0.0f;
            if (player->length > 3.0f)
                player->rate = 0.8000000715255737f / (player->length - 3.0f);
            else
                player->rate = 1.0f;
        }
        return;
    }
    case 2:
        FaceAnchor(player);
        if (func_05EB58(player->animator, 0))
            player->phase = 3;
        if (func_05EB30(player->animator) < 0.06666667014360428f)
            return;
    case 3:
        CheckRelease(player, pad);
        FaceAnchor(player);
        player->facing.w = 0.0f;
        Sub(&player->heading, &player->anchor->position, &player->position);
        Normalize(&player->heading);
        Sub(&delta, &player->anchor->position, &player->start);
        if (player->length > 3.0f)
            SetLength(&delta, player->length - 3.0f);
        else
            SetLength(&delta, player->length);
        Add(&delta, &delta, &player->start);
        {
            float whole = 1.0f;
            float next = player->rate + player->progress;

            player->progress = *Smaller(&whole, &next);
        }
        MoveAlong(&player->position, player, &delta, player->progress);
        if (player->progress >= 1.0f || player->released) {
            float speed;

            player->airborne = 1;
            player->jump = player->jump29C;
            {
                float most = 0.8000000715255737f, share = player->speed270 / D_00137FB0.top_speed;

                speed = *Smaller(&most, &share) * 0.20000000298023224f;
            }
            Launch(player, speed);
            DropHook(player);
        }
        return;
    case 4: {
        AnchorSettings *settings = player->anchor->settings;
        float ground;

        if (!((D_00104194->layout == 2 ? pad->buttons & 0x2200 : pad->buttons & 0x2000) && player->gadget == 16)) {
            float most = 0.20000001788139343f;
            float lift = player->velocity.y + 0.20000001788139343f;

            player->airborne = 1;
            player->jump = *Smaller(&most, &lift);
            Launch(player, 0.42000001668930054f);
            DropHook(player);
            return;
        }
        Sub(&player->heading, &player->anchor->position, &player->position);
        Normalize(&player->heading);
        Spring(&player->length, &player->stretch, settings->rope_length, 0.10000000149011612f, 0.20000000298023224f, 0.25f);
        Sub(&delta, &player->position, &player->anchor->position);
        SetLength(&delta, player->length);
        Add(&player->position, &player->anchor->position, &delta);
        Copy4(&before, &player->position);
        Add(&player->position, &player->position, &player->velocity);
        player->position.y -= 0.03999999910593033f;
        Sub(&delta, &player->position, &player->anchor->position);
        SetLength(&delta, player->length);
        Add(&player->position, &player->anchor->position, &delta);
        Sub(&player->velocity, &player->position, &before);
        ScaleBy(&player->velocity, 0.9900000095367432f);
        push = pad->stick;
        if (player->pushed) {
            Copy(&push, &player->push);
            if (Dot(&player->push, &player->velocity) < 0.0f)
                player->pushed = 0;
            else if (-delta.y < 2.0f)
                player->pushed = 0;
        } else {
            ScaleBy(&push, 0.006000000052154064f);
        }
        Scale(&normal, &push, 2.0f);
        Add(&player->velocity, &player->velocity, &normal);
        Copy(&delta, &GetCamera()->forward);
        delta.y = 0.0f;
        Normalize(&delta);
        if (func_053928(player, &ground, &normal))
            return;
        if (player->position.y < ground + 0.4000000059604645f)
            player->position.y = ground + 0.4000000059604645f;
        return;
    }
    }
}
