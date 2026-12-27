/* RAC5 role
 * Symbol: func_05E570
 * Name: UpdateFlightMode
 * Kind: inferred
 * Subsystem: Player / Flight mode
 * Confidence: high
 * Behavior: Runs one frame of the flight mode of the player. It counts five
 *   timers down and picks the engine sound. In modes 2, 3 and 4 it reads the
 *   controls, chooses a speed goal from the pitch and the active boosts, moves
 *   the player along the heading with wind, slope or fall, pushes it out of
 *   walls and starts a crash when it hits one almost head on. Then it looks
 *   for the ground, changes between ground, air and flight, follows the ground
 *   normal with the heading, treats a landing upside down as a crash and moves
 *   the height toward its goal. In mode 5 the crashed player slides on; when
 *   that time is over the screen fades, the nearest route point is found and
 *   the player starts again from there.
 * Evidence: It works on the flight record D_00253DF8 and calls func_05C558
 *   for the controls, func_0601C8 to change the mode, func_060C98 to start
 *   mode 5, func_05D6E0 for the orientation, func_05D5D8 for the ground and
 *   func_0152D0 for the nearest route point. A crash needs a lost movement
 *   within 30 degrees of the velocity, or more than 70 percent of the speed
 *   lost. The meaning of the numbers 2, 3 and 4 follows from the neighbours;
 *   the name of the ride in the game is not proven here.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x05E6F0
 */

/* LEVEL_03.REL:0x05E6F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    float value;
    float target;
    float velocity;
    float gain;
    float damping;
    float limit;
} Smoother;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Route;

typedef struct {
    Route *routes[8];
    unsigned char kinds[8];
    char pad28[4];
    void *effect;
} RouteTable;

typedef struct {
    char pad00[0x54];
    RouteTable *table;
} Setup;

typedef struct {
    char pad00[0x54];
    unsigned char *active;
} Object;

typedef struct {
    Vec4 normal;
    Vec4 wind;
    Vec4 position;
    Vec4 last_position;
    Vec4 slide;
    Smoother smoothers[9];
    float drag;
    float reach;
    float fuel;
    float climb;
    char pad138[8];
    float loops;
    float rolls;
    char pad148[0x10];
    unsigned char surface;
    unsigned char zone;
    char pad15A[2];
    float slide_time;
    float restart_time;
    void *saved_update;
    Setup *setup;
    Object *object;
    int boosted;
    char *voice;
    char pad178[8];
    Sound *slow_sound;
    Sound *ground_sound;
    Sound *air_sound;
    char pad18C[8];
    Sound *crash_sound;
    float boost_time;
    float flight_time;
    float dive_time;
    float fire_delay;
    char pad1A8[4];
    float fire_time;
    float fall_time;
    char pad1B4[2];
    unsigned char crashed;
} RideState;

typedef struct {
    float speed;
    float gain;
    float damping;
    float pitch;
} Handling;

typedef struct {
    Matrix matrix;
} Actor;

typedef struct {
    Matrix matrix;
    char pad040[0xC8];
    unsigned short mode;
    char pad10A[0xAA];
    Vec3 velocity;
    char pad1C0[0x40];
    Vec4 heading;
    Vec4 wanted_heading;
    Vec4 heading_velocity;
    float heading_gain;
    float heading_damping;
    float heading_limit;
    Smoother push;
    char pad254[0x38];
    float jump;
    char pad290[0x4C];
    Smoother height;
    char pad2F4[0x2A8];
    Actor *actor;
} Player;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    char pad0E[0x12];
} Hit;

extern "C" {
extern RideState D_00253DF8;
extern Handling D_0020CF90;
extern Handling D_0020CFC8;
extern const Vec3 D_00230D88;
extern float D_0020791C;
extern unsigned char D_0020CF3C;
extern float D_0020CF4C;
extern int D_0020CF50;
extern int D_0020CFFC;

extern float acosf(float x);
extern float fabsf(float x);
extern float fmodf(float x, float y);
extern float sqrtf(float x);
extern void func_001438(float angle);
extern void func_003720(int first, int second, float x, float y);
extern void func_0038F0(Vec4 *direction, int first, int second, float strength);
extern int func_0152D0(Vec3 *out, Route *route, Vec3 *query, Vec3 *direction, float *distance, int *index, float *share);
extern int func_01F910(Vec3 *out, Vec3 *point, Vec3 *push, Vec3 *offset, float *distance, Hit *hit, Vec3 *from, int mask, float radius, int b, int unused);
extern void func_03A0C0(Player *player);
extern void func_047788(Player *player, float step, float radius, float lift, int mask, int value);
extern void func_05BEB0(Player *player, int move_to_route);
extern void func_05C558(Player *player);
extern void func_05D328(Player *player);
extern int func_05D5D8(Player *player, float *ground, Vec4 *normal, float reach);
extern void func_05D6E0(Player *player);
extern void func_05E0F8(Player *player, Vec4 *heading, float speed);
extern int func_05E2F8(Player *player);
extern void func_0601C8(Player *player, unsigned char from, unsigned char to);
extern void func_0607D8(Player *player, Route *route, int index, int to_ground, int turn);
extern int func_060C50(int value);
extern void func_060C98(Player *player);
extern void func_061160(Player *player);
extern void func_061740(Sound *sound);
extern void func_0807B0(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_0A5D80(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A5DB8(int index);
extern unsigned int func_12CF00(void);
extern int func_1342E8(void *effect, float time);
extern void func_134320(Object *object);
extern void func_134328(Object *object);
extern void func_134330(Object *object, int side);
extern unsigned int func_203908(float value);

void func_05E570(Player *player);
}

inline Vec3 *AsVec3(Vec4 *v)
{
    return (Vec3 *)v;
}

template <class A, class B> inline void Copy(A *out, const B *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

template <class A, class B> inline void Negate(A *out, const B *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

template <class A, class B> inline void Add(A *v, const B *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

template <class A, class B, class C> inline void Subtract(A *out, const B *a, const C *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Scale(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

template <class A, class B, class C> inline void Cross(A *out, const B *a, const C *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

inline float LengthXZ(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

inline float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-7f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

inline const float *ClampRef(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

inline float Clamp(float value, float low, float high)
{
    value = *ClampRef(&value, &low, &high);
    return value;
}
inline float Share(float value, float low, float high)
{
    float share = (value - low) / (high - low);
    float least = 0.0f;
    float most = 1.0f;

    share = *ClampRef(&share, &least, &most);
    return share;
}

inline float Share(float value, float high)
{
    float share = value / high;
    float least = 0.0f;
    float most = 1.0f;

    share = *ClampRef(&share, &least, &most);
    return share;
}

inline float ClampTo(const float *value, float low, float high)
{
    return *ClampRef(value, &low, &high);
}

inline int *MinRef(int *a, int *b)
{
    return *a < *b ? a : b;
}

inline unsigned int *MinRefU(unsigned int *a, unsigned int *b)
{
    return *a < *b ? a : b;
}

inline float &TimeStep()
{
    return D_0020791C;
}

inline int Steps()
{
    int count = (int)(TimeStep() * 59.998802f);
    int most = 2;

    return *MinRef(&count, &most);
}

inline unsigned int Min(unsigned int a, unsigned int b)
{
    return *MinRefU(&a, &b);
}

inline unsigned int StepsU()
{
    return Min(func_203908(TimeStep() * 59.998802f), 2u);
}

inline void Step(float *value, float *velocity, float target, float gain, float damping, float limit)
{
    int count = Steps();
    int i;

    for (i = 0; i < count; i++) {
        *velocity = (target - *value) * gain - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

inline void Spring(float *value, float *velocity, float target, float gain, float damping, float limit)
{
    unsigned int count = StepsU();
    unsigned int i;

    for (i = 0; i < count; i++) {
        *velocity += (target - *value) * gain - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

inline void Play(Object *object, Sound *sound)
{
    if (sound)
        func_0807B0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

inline void TurnHeading(Player *player)
{
    Step(&player->heading.x, &player->heading_velocity.x, player->wanted_heading.x, player->heading_gain, player->heading_damping, player->heading_limit);
    Step(&player->heading.y, &player->heading_velocity.y, player->wanted_heading.y, player->heading_gain, player->heading_damping, player->heading_limit);
    Step(&player->heading.z, &player->heading_velocity.z, player->wanted_heading.z, player->heading_gain, player->heading_damping, player->heading_limit);
    Normalize(&player->heading);
}

inline int IsBlocked(float lost, float speed, const Vec3 *way, const Vec3 *direction)
{
    int blocked = 0;

    if (lost >= (1.0f / 25.0f) && speed >= (2.0f / 25.0f)) {
        if (acosf(Dot(way, direction)) < 0.5235988f)
            blocked = 1;
        else if (lost / speed > 0.7f)
            blocked = 1;
    }
    return blocked;
}

void func_05E570(Player *player)
{
    Vec3 start; /* stored and never read */

    if (D_0020CFFC >= 0)
        return;
    if (D_00253DF8.slide_time != 0.0f) {
        D_00253DF8.slide_time -= 1.0f;
        if (D_00253DF8.slide_time <= 0.0f)
            D_00253DF8.slide_time = 0.0f;
    }
    if (D_00253DF8.fire_delay != 0.0f) {
        D_00253DF8.fire_delay -= 1.0f;
        if (D_00253DF8.fire_delay <= 0.0f)
            D_00253DF8.fire_delay = 0.0f;
    }
    if (D_00253DF8.dive_time != 0.0f) {
        D_00253DF8.dive_time -= 1.0f;
        if (D_00253DF8.dive_time <= 0.0f)
            D_00253DF8.dive_time = 0.0f;
    }
    if (D_00253DF8.boost_time != 0.0f) {
        D_00253DF8.boost_time -= 1.0f;
        if (D_00253DF8.boost_time <= 0.0f)
            D_00253DF8.boost_time = 0.0f;
    }
    if (D_00253DF8.fire_time != 0.0f) {
        D_00253DF8.fire_time -= 1.0f;
        if (D_00253DF8.fire_time <= 0.0f)
            D_00253DF8.fire_time = 0.0f;
    }
    if (player->mode == 3)
        D_00253DF8.flight_time += 1.0f;
    if (!func_1342E8(D_00253DF8.setup->table->effect, 0.0f))
        D_00253DF8.fall_time += 1.0f;
    else
        D_00253DF8.fall_time = 0.0f;
    if (D_0020CF50 > 0 && D_0020CF4C < 0.6f)
        func_061740(D_00253DF8.slow_sound);
    else if (player->mode == 3)
        func_061740(D_00253DF8.air_sound);
    else
        func_061740(D_00253DF8.ground_sound);
    func_03A0C0(player);
    func_001438(0.80285144f);

    if (player->mode != 5) {
        Vec3 before;
        Vec3 reached;
        Vec3 lost;
        Vec3 direction;
        Vec3 way;
        float lost_length;
        float speed;
        float share;
        float ground;

        func_05C558(player);
        func_05D328(player);
        if (D_00253DF8.object) {
            *D_00253DF8.object->active = 1;
            if (player->mode == 3)
                func_134328(D_00253DF8.object);
            else
                func_134320(D_00253DF8.object);
            if (D_00253DF8.boost_time != 0.0f) {
                if (player->mode == 3)
                    func_134330(D_00253DF8.object, 2);
                else
                    func_134330(D_00253DF8.object, 1);
            } else {
                func_134330(D_00253DF8.object, 0);
            }
        }

        switch (player->mode) {
        case 2:
            player->push.gain = D_0020CFC8.gain;
            share = Share(D_00253DF8.smoothers[1].value, D_0020CFC8.pitch);
            player->push.target = Lerp(D_0020CFC8.speed, 0.16799998f, fabsf(share));
            if (D_00253DF8.boost_time != 0.0f)
                player->push.target += (0.16666667f * STEP);
            break;
        case 3:
            player->push.gain = D_0020CF90.gain;
            share = D_00253DF8.smoothers[1].value / D_0020CF90.pitch;
            if (share < 0.0f)
                player->push.target = fabsf(share) * (0.116666704f * 30.0f / 25.0f) + (0.45000002f * STEP);
            else
                player->push.target = share * -0.43799996f + (0.45000002f * STEP);
            break;
        case 4:
            if (D_00253DF8.dive_time != 0.0f)
                player->push.target = -0.036f;
            else
                player->push.target = D_0020CFC8.speed;
            if (D_00253DF8.boost_time != 0.0f)
                player->push.target += (0.16666667f * STEP);
            player->push.gain = D_0020CF90.gain;
            break;
        }
        if (func_060C50(1)) {
            player->push.target += 0.32f;
            player->push.gain = 0.1f;
            D_00253DF8.zone = 0;
        }
        if (func_060C50(2) && player->mode == 2) {
            if (D_0020CFC8.speed > player->push.target)
                player->push.target += player->push.target * -0.28f / D_0020CFC8.speed;
            else
                player->push.target += -0.28f;
            player->push.gain = 0.1f;
            D_00253DF8.zone = 0;
        }
        if (D_00253DF8.boosted)
            player->push.target += (3.0f / 50.0f);
        player->push.target = ClampTo(&player->push.target, 0.0f, 0.96f);
        Step(&player->push.value, &player->push.velocity, player->push.target, player->push.gain, player->push.damping, player->push.limit);
        D_00253DF8.reach = Share(player->push.value, D_0020CFC8.speed, 0.96f) * (0.45000002f * STEP) + (0.45000002f * STEP);

        Copy(&start, &player->matrix.position);
        if (player->mode == 4) {
            D_00253DF8.climb -= (0.004f * (STEP * STEP));
            if (D_00253DF8.climb < -(0.3f * STEP))
                D_00253DF8.climb = -(0.3f * STEP);
            player->matrix.position.y += D_00253DF8.climb;
            player->heading.y = 0.0f;
            func_05E0F8(player, &player->heading, player->push.value);
        } else if (player->mode == 3) {
            float fall = D_00253DF8.fall_time * -(0.004f * (STEP * STEP));

            if (fall < -(0.3f * STEP))
                fall = -(0.3f * STEP);
            player->matrix.position.y += fall;
            func_05E0F8(player, &player->heading, player->push.value);
        } else {
            int slope = 0;

            player->heading.y = 0.0f;
            if (D_0020CF3C && (D_0020CF50 <= 0 || D_0020CF4C > 0.0f))
                slope = 1;
            func_05E0F8(player, &player->heading, player->push.value);
            if (slope)
                func_061160(player);
            else
                D_00253DF8.drag = 1.0f;
        }
        player->height.value = player->height.target = player->matrix.position.y;
        func_05E2F8(player);

        Copy(&before, &player->matrix.position);
        Copy(&reached, &player->actor->matrix.position);
        Copy(&player->matrix.position, &reached);
        func_047788(player, 0.75f, D_00253DF8.reach, 0.0f, 0x68, 0);
        Subtract(&lost, &reached, &player->matrix.position);
        Subtract(&player->matrix.position, &before, &lost);
        lost_length = LengthXZ(&lost);
        speed = LengthXZ(&player->velocity);
        if (speed > 0.0f)
            Scale(&direction, 1.0f / Length(&player->velocity), &player->velocity);
        if (lost_length > 0.0f)
            Scale(&way, 1.0f / Length(&lost), &lost);

        bool blocked = IsBlocked(lost_length, speed, &way, &direction) != 0;

        if (blocked) {
            Hit hit;
            Vec3 out;
            Vec3 point;
            Vec3 push;
            Vec3 offset;
            Vec3 from;
            float distance;
            bool crash = true;

            Play(D_00253DF8.object, D_00253DF8.crash_sound);
            Copy(&from, &player->matrix.position);
            from.y += 0.75f;
            if (func_01F910(&out, &point, &push, &offset, &distance, &hit, &from, 0x68, D_00253DF8.reach, 0, 0)) {
                if (hit.flags & 8)
                    crash = false;
            }
            if (crash) {
                func_060C98(player);
                func_05D6E0(player);
                return;
            }
        }

        if (player->mode == 2) {
            Vec3 side;
            int surface = func_05D5D8(player, &ground, &D_00253DF8.normal, 0.2f);

            if (surface == 5) {
                D_00253DF8.surface = 1;
            } else if (surface == 3) {
                D_00253DF8.surface = 2;
            } else if (surface == 1) {
                func_0601C8(player, player->mode, 4);
                D_00253DF8.climb = player->jump * 0.25f;
                Copy(&D_00253DF8.normal, &D_00230D88);
            } else {
                D_00253DF8.surface = 0;
            }
            if (surface != 1)
                player->height.target = ground;
            Cross(&side, &player->heading, &D_00253DF8.normal);
            Cross(&player->wanted_heading, &D_00253DF8.normal, &side);
            TurnHeading(player);
        } else if (player->mode == 4) {
            int surface;

            player->height.target = player->matrix.position.y;
            surface = func_05D5D8(player, &ground, &D_00253DF8.normal, 0.2f);
            if (surface != 1) {
                if (player->matrix.position.y < ground)
                    player->height.target = ground;
                if (D_00253DF8.climb < 0.0f) {
                    func_0601C8(player, player->mode, 2);
                    if (surface == 5)
                        D_00253DF8.surface = 1;
                    else if (surface == 3)
                        D_00253DF8.surface = 2;
                    else
                        D_00253DF8.surface = 0;
                    player->height.target = ground;
                }
            } else {
                RouteTable *table;

                D_00253DF8.surface = 0;
                table = D_00253DF8.setup->table;
                if (D_00253DF8.boost_time > 0.0f && func_1342E8(table->effect, 0.0f))
                    func_0601C8(player, player->mode, 3);
                Copy(&D_00253DF8.normal, &D_00230D88);
            }
        } else if (player->mode == 3) {
            player->height.target = player->matrix.position.y;
            if (player->heading.y <= 1e-05f || D_00253DF8.fall_time > 0.0f) {
                int surface = func_05D5D8(player, &ground, &D_00253DF8.normal, 0.2f);

                if (surface != 1) {
                    if (fabsf(WrapAngle(D_00253DF8.smoothers[7].value)) > 0.34906587f) {
                        func_060C98(player);
                        func_05D6E0(player);
                        D_00253DF8.rolls = 0.0f;
                        D_00253DF8.loops = 0.0f;
                        return;
                    }
                    func_0601C8(player, player->mode, 2);
                    if (surface == 5)
                        D_00253DF8.surface = 1;
                    else if (surface == 3)
                        D_00253DF8.surface = 2;
                    else
                        D_00253DF8.surface = 0;
                    player->height.target = ground;
                    player->velocity.y = 0.0f;
                } else {
                    D_00253DF8.surface = 0;
                    Copy(&D_00253DF8.normal, &D_00230D88);
                }
            } else {
                Copy(&D_00253DF8.normal, &D_00230D88);
            }
            if (D_00253DF8.boost_time <= 0.0f && player->mode == 3)
                func_0601C8(player, player->mode, 4);
        }
        Spring(&player->height.value, &player->height.velocity, player->height.target, 0.2f, player->height.damping, player->height.limit);
        player->matrix.position.y = player->height.value;
        func_05D6E0(player);
        return;
    }

    if (D_00253DF8.crashed == 1) {
        Copy(&player->matrix.position, &D_00253DF8.last_position);
        Negate(&player->wanted_heading, &D_00253DF8.slide);
        TurnHeading(player);
        Add(&player->matrix.position, &D_00253DF8.slide);
        if (D_00253DF8.slide_time < 100.0f) {
            D_00253DF8.climb -= (0.004f * (STEP * STEP));
            player->matrix.position.y += D_00253DF8.climb;
        }
        D_00253DF8.smoothers[0].value = 0.0f;
        CopyMatrix(&player->actor->matrix, &player->matrix);
        Copy(&D_00253DF8.last_position, &player->matrix.position);
        Copy(&player->matrix.position, &D_00253DF8.position);
        func_047788(player, 0.75f, (0.90000004f * STEP), 0.0f, 0x68, 0);
    }
    if (D_00253DF8.slide_time == 0.0f) {
        func_0A5D80(0, 0xFF000000, 0x26, 0x26, 2, 0);
        if (D_00253DF8.restart_time != 0.0f) {
            D_00253DF8.restart_time -= 1.0f;
            if (D_00253DF8.restart_time <= 0.0f)
                D_00253DF8.restart_time = 0.0f;
        }
        if (D_00253DF8.restart_time == 0.0f || func_0A5DB8(0)) {
            Vec3 closest;
            Vec3 point;
            RouteTable *table = D_00253DF8.setup->table;
            int index = 0;
            float best = 100000.0f;
            int route = -1;
            int found = 0;
            unsigned int i;

            for (i = 0; i < 8 && table->routes[i]; i++) {
                unsigned int kind = func_12CF00();

                if (kind == table->kinds[i] || kind == 5) {
                    float distance = 250000.0f;
                    int nearest;
                    Route **entry = &table->routes[i];
                    float share;

                    if (func_0152D0(&point, *entry, AsVec3(&player->matrix.position), 0, &distance, &nearest, &share) && distance < best) {
                        best = distance;
                        found = 1;
                        route = i;
                        Copy(&closest, &point);
                        index = nearest;
                    }
                }
            }
            if (!found) {
                route = 0;
                index = table->routes[0]->count - 1;
                Copy(&closest, &table->routes[0]->points[index]);
            } else if (index) {
                index--;
            }
            func_05BEB0(player, 0);
            func_0607D8(player, table->routes[route], index, 1, 1);
            func_05D6E0(player);
            func_03A0C0(player);
            func_0038F0(&player->wanted_heading, 0x63, 3, 1.0f);
            func_003720(10, 3, 6.0f, 1.0f);
        }
    }
}
