/* RAC5 role
 * Symbol: func_051DB8
 * Name: UpdatePlayerOnTrack
 * Kind: descriptive
 * Subsystem: Player / Track riding
 * Confidence: medium
 * Behavior: Runs one frame of a player who rides on a track object kept at
 *   0xCA4. By the state at 0x108 it moves the player along the track, blends a
 *   landing onto it, lets the player fall off with normal air control, throws
 *   the player back along the track after a hit, or swings back to the point
 *   where the ride ended. In each state the point on the track and the heading
 *   are followed with damped springs, the jump offset at 0xCB4 is advanced
 *   with its gravity, and the animation and the next request at 0xCC4 are
 *   chosen. At the end the player is set at the board point plus the jump
 *   offset, collisions with objects on the track are tested through
 *   func_0512E8, and the body is placed at the player.
 * Evidence: func_051980 advances the path timer over a keyframe track,
 *   func_0517C8 turns the stick and the buttons into a lean or jump request
 *   for the same record, and func_051B70 reports that the end of the track is
 *   passed. func_0512E8 tests the movement against hazards and pushers of the
 *   track. func_104A18 is VEC_LookAtUpLeft. The player layout is that of
 *   LEVEL_16:0x044420 and LEVEL_16:0x046840; the names of the state numbers
 *   are inferred from the code.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x051DB8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x051DB8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Track Track;
typedef struct Hazard Hazard;
typedef struct Trail Trail;

typedef struct Placement {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 pos;
} Placement;

typedef struct Body {
    Placement place;
} Body;

typedef struct RideSetup {
    char pad00[0x10];
    Track *track;
    float speed;
    Track *tracks[1];
} RideSetup;

typedef struct Ride {
    char pad00[0x54];
    RideSetup *setup;
} Ride;

typedef struct Player {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 pos;
    char pad040[0xC2];
    short next_state;
    char pad104[4];
    unsigned short ride_state;
    unsigned short next_ride_state;
    char pad10C[0xF4];
    Vec4 heading;
    Vec4 target;
    Vec4 turn;
    char pad230[0xC];
    float push;
    float push_target;
    float push_rate;
    float push_stiffness;
    float push_damping;
    float push_limit;
    char pad254[0x18];
    float stick;
    char pad270[0x6C];
    float height;
    float target_height;
    float height_speed;
    char pad2E8[0x84];
    int animation;
    char pad370[0x22C];
    Body *body;
    char pad5A0[0x28];
    int remote;
    char pad5CC[0x3A0];
    float health;
    char pad970[0x304];
    unsigned int ride_flags;
    Vec3 leave;
    char padC84[4];
    int key;
    char padC8C[0xC];
    Vec3 swing;
    Ride *ride;
    Vec3 board;
    float jump;
    float jump_speed;
    float gravity;
    float jump_height;
    int request;
    int track_index;
    float blend;
    float hit_wait;
    float back_speed;
    char padCD8[0x14];
    Hazard *hazard;
    Trail *trail;
} Player;

extern struct {
    float step;
} D_0018E324;
extern unsigned char D_0018E494;
extern unsigned char D_00195954;
extern unsigned char D_001DCAE0;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_035F50(Player *player, int slot, unsigned int key);
extern float func_043C80(Player *player);
extern void func_044210(Player *player, Vec4 *direction, float amount);
extern void func_045B00(Player *player, float speed);
extern void func_045B30(Player *player);
extern int func_0460A0(Player *player);
extern int func_048C50(Player *player, unsigned int animation, float blend, int a, int b, float start);
extern int func_048CB0(Player *player);
extern void func_04EF88(Player *player, Vec3 *from, Vec3 *to, Vec4 *direction);
extern int func_04F2D0(Vec4 *direction, Track *track, int key, float shortest);
extern void func_050A00(Player *player);
extern void func_0512E8(Player *player, Vec3 *movement, Track *track);
extern void func_0517C8(Player *player);
extern int func_051980(float step, Vec3 *point, Player *player, Track *track);
extern int func_051B70(Player *player, Track *track, int result);
extern void func_051D38(Player *player, Vec3 *point, int enabled);
extern float func_070160(Body *body);
extern int func_070188(Body *body, int channel);
extern void func_0703D8(Body *body, unsigned int animation, float blend, int a, int b, float start);
extern void func_104A18(Vec4 *right, Vec4 *up, Vec4 *front);
extern void func_125358(Body *body, int kind);
extern void func_125360(Trail **trail, Body *body, int flag);
extern void func_125388(Hazard *hazard, Vec3 *point);
extern void func_125390(Hazard *hazard);
extern unsigned int func_18A360(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline int Min(int a, int b)
{
    return *MinRef(&a, &b);
}

static inline const unsigned int *MinUnsignedRef(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline unsigned int MinUnsigned(unsigned int a, unsigned int b)
{
    return *MinUnsignedRef(&a, &b);
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    float s = 1.0f - t;

    Set(out, a->x * s + b->x * t, a->y * s + b->y * t, a->z * s + b->z * t);
}

static inline void Scale(Vec4 *v, float k)
{
    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (square < 2.3841858e-07f)
        return;
    length = Sqrt(square);
    Scale(v, 1.0f / length);
}

static inline void CopyPlacement(Placement *out, const Placement *in)
{
    out->front.x = in->front.x;
    out->front.y = in->front.y;
    out->front.z = in->front.z;
    out->front.w = in->front.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static inline int GetSteps(void)
{
    return Min((int)(D_0018E324.step * 59.998802f), 2);
}

static inline unsigned int GetUnsignedSteps(void)
{
    return MinUnsigned(func_18A360(D_0018E324.step * 59.998802f), 2);
}

static inline void Spring(float *value, float target, float *rate, float stiffness, float damping, float limit)
{
    int count = GetSteps();
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *rate * damping;

        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void SpringVector(Vec3 *value, const Vec3 *target, Vec3 *rate, float stiffness, float damping, float limit)
{
    Spring(&value->x, target->x, &rate->x, stiffness, damping, limit);
    Spring(&value->y, target->y, &rate->y, stiffness, damping, limit);
    Spring(&value->z, target->z, &rate->z, stiffness, damping, limit);
}

static inline void Approach(float *value, float target, float *rate, float stiffness, float damping, float limit)
{
    unsigned int count = GetUnsignedSteps();
    unsigned int i;

    for (i = 0; i < count; i++) {
        float next = *rate + ((target - *value) * stiffness - *rate * damping);

        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void ApproachVector(Vec4 *value, const Vec4 *target, Vec4 *rate, float stiffness, float damping, float limit)
{
    Approach(&value->x, target->x, &rate->x, stiffness, damping, limit);
    Approach(&value->y, target->y, &rate->y, stiffness, damping, limit);
    Approach(&value->z, target->z, &rate->z, stiffness, damping, limit);
}

static inline void TurnToTarget(Player *player)
{
    ApproachVector(&player->heading, &player->target, &player->turn, 0.1f, 0.2f, 0.4f);
    Normalize(&player->heading);
    func_104A18(&player->right, &player->up, &player->heading);
    Copy((Vec3 *)&player->front, (Vec3 *)&player->heading);
}

void func_051DB8(Player *player)
{
    Vec3 from;
    Vec3 target;
    Vec3 step;
    Vec3 center;
    RideSetup *setup;
    Track *track;
    int attached;

    if (player->ride == 0)
        return;
    setup = player->ride->setup;
    track = player->track_index >= 0 ? setup->tracks[player->track_index] : setup->track;
    player->ride_flags &= ~1u;
    attached = 0;
    switch (player->ride_state) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6: {
        int result;

        player->ride_flags |= 1;
        result = func_051980(setup->speed, &target, player, track);
        from = target;
        if (player->ride_state == 2) {
            float t = player->blend / 60.001194f;

            Lerp(&target, &target, &player->board, t);
            player->blend -= 1.0f;
            if (player->blend <= 0.0f) {
                player->blend = 0.0f;
                player->ride_state = 3;
                player->next_ride_state = 3;
            }
        }
        if (func_051B70(player, track, result)) {
            if (!(player->ride_state >= 2 && player->ride_state <= 4))
                player->jump_speed = 0.0f;
            player->request = 5;
            player->jump_height = target.y;
        } else {
            func_0517C8(player);
            step = player->board;
            attached = 1;
            func_04F2D0(&player->target, track, player->key, 0.015625f);
            SpringVector(&player->board, &target, &player->swing, 0.2f, 0.4f, 0.8f);
            TurnToTarget(player);
            if (func_070188(player->body, 0)) {
                if (player->animation == 0x46)
                    player->request = 1;
                if (player->animation == 0x45 || player->animation == 0x46)
                    func_048C50(player, 0x42, 0.25f, 0, 1, 0.0f);
            }
            if (player->ride_state == 6)
                func_050A00(player);
            if ((player->ride_state == 1 || player->ride_state == 6) && func_048CB0(player) != 0x5E) {
                func_04EF88(player, &step, &player->board, &player->heading);
                if (player->trail == 0 && D_001DCAE0 == 0) {
                    func_125358(player->body, 2);
                    func_125360(&player->trail, player->body, 0);
                }
            }
        }
        if (player->ride_state >= 2 && player->ride_state <= 4) {
            player->jump += player->jump_speed;
            player->jump_speed -= player->gravity;
            if (player->jump < 0.0f) {
                if (D_001DCAE0 == 0)
                    func_125358(player->body, 2);
                player->jump = 0.0f;
                player->request = 1;
                player->animation = 0x42;
                func_0703D8(player->body, 0x42, 0.25f, 0, 1, 0.0f);
            }
        }
        break;
    }
    case 9:
        SpringVector(&player->board, &player->leave, &player->swing, 0.05f, 0.4f, 0.8f);
        TurnToTarget(player);
        if (fabsf(player->swing.x) < 0.01f && fabsf(player->swing.y) < 0.01f && fabsf(player->swing.z) < 0.01f) {
            if (player->health <= 0.0f || D_00195954) {
                player->next_state = 0x2C;
            } else {
                player->next_state = 0;
                func_048C50(player, 0, 0.4f, 0, 1, 0.0f);
            }
            player->height_speed = 0.0f;
            player->target_height = player->height = player->board.y + player->jump;
        }
        break;
    case 5:
        player->ride_flags |= 1;
        TurnToTarget(player);
        func_045B00(player, -player->gravity);
        func_045B30(player);
        func_0460A0(player);
        Spring(&player->push, player->push_target, &player->push_rate, player->push_stiffness, player->push_damping, player->push_limit);
        func_044210(player, &player->target, player->push);
        player->stick = 1.0f;
        func_043C80(player);
        CopyPlacement(&player->body->place, (Placement *)player);
        if (D_00195954 && player->jump_height - player->pos.y > 1.0f)
            player->next_state = 0x2C;
        return;
    case 7:
        player->hit_wait = 15.0f;
        attached = 1;
        func_051980(-player->back_speed, &target, player, track);
        from = target;
        func_04F2D0(&player->target, track, player->key, 0.015625f);
        SpringVector(&player->board, &target, &player->swing, 0.2f, 0.4f, 0.8f);
        TurnToTarget(player);
        player->jump += player->jump_speed;
        player->jump_speed -= player->gravity;
        player->jump = (player->jump + fabsf(player->jump)) * 0.5f;
        if (func_070188(player->body, 0) && player->animation == 0x13) {
            if (player->health <= 0.0f) {
                player->next_state = 0x2C;
            } else if (player->jump <= 0.0f) {
                player->request = 1;
                player->jump = 0.0f;
                func_048C50(player, 0x42, 0.25f, 0, 1, 0.0f);
            }
        }
        break;
    case 8:
        player->hit_wait = 15.0f;
        attached = 1;
        func_051980(-player->back_speed, &target, player, track);
        from = target;
        func_04F2D0(&player->target, track, player->key, 0.015625f);
        SpringVector(&player->board, &target, &player->swing, 0.2f, 0.4f, 0.8f);
        TurnToTarget(player);
        if ((func_070160(player->body) > 0.8f || func_070188(player->body, 0)) && player->animation == 0x3D) {
            if (player->health <= 0.0f) {
                player->next_state = 0x2C;
            } else {
                if (player->jump > 0.0f) {
                    player->request = 4;
                    player->animation = 5;
                } else {
                    player->request = 1;
                    player->animation = 0x42;
                }
                func_0703D8(player->body, player->animation, 0.25f, 0, 1, 0.0f);
            }
            func_125390(player->hazard);
        } else {
            Set(&center, player->pos.x, player->pos.y + 0.75f, player->pos.z);
            func_125388(player->hazard, &center);
        }
        break;
    }
    if (player->remote == 0) {
        func_035F50(player, 4, 0x2DF5E520);
        func_035F50(player, 5, 0x2DF5E520);
    }
    Copy(&target, (Vec3 *)&player->pos);
    Copy((Vec3 *)&player->pos, &player->board);
    player->pos.y += player->jump;
    func_051D38(player, &from, attached);
    player->hit_wait -= 1.0f;
    if (player->hit_wait < 0.0f) {
        Subtract(&step, (Vec3 *)&player->pos, &target);
        func_0512E8(player, &step, track);
    }
    CopyPlacement(&player->body->place, (Placement *)player);
    if (D_00195954)
        D_0018E494 = 0;
}
