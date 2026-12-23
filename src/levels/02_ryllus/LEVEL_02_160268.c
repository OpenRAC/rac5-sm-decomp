/* RAC5 role
 * Symbol: func_160268
 * Name: SetFlingerBodyState
 * Kind: inferred
 * Subsystem: Enemies / Bot flinger
 * Confidence: medium
 * Behavior: Does nothing when the old and the new state are equal. Otherwise
 *   it ends the old state (scales the body and its linked object back, or
 *   plays a stop sound), then enters the new one: starts its animation and
 *   sound, alerts the group members that are within 8 units, starts a beam
 *   effect, or passes state 6 to both arms. It reports the new state to
 *   func_160830 and stores it in the object.
 * Evidence: func_0835F8 starts an animation by index, func_160E60 is the
 *   accepted state change of the arms, func_1698B8 is the accepted state
 *   change of the group enemies and func_12BD50 multiplies the matrix of the
 *   body with a scale matrix. The names of the seven states are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x160268; one complete USA placement
 */

/* LEVEL_02.REL:0x160268 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct Object Object;

typedef struct {
    Object *object;
    char pad_04[0x18];
} Member;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Member *members;
} Group;

typedef struct {
    char pad_00[0x4C];
    Group *group;
    char pad_50[0x10];
    Vec3 velocity;
    char pad_6C[0x57];
    unsigned char fired;
    char pad_C4[2];
    unsigned char linked;
    char pad_C7[5];
    Object *target;
} Motion;

typedef struct {
    char pad_00[4];
    Object *arms[2];
    char pad_0C[0xC0];
    char beam[0x28];
    void *fire_voice;
    void *hum_voice;
} State;

typedef struct {
    char pad_00[8];
    float speed;
} Pose;

struct Object {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[2];
    Pose *pose;
    char pad_4C[8];
    Motion *motion;
    State *record;
};

typedef struct {
    char pad_000[0x200];
    Vec3 aim;
    char pad_20C[4];
    Vec3 goal;
} Player;

extern Sound *D_0020922C;
extern Sound *D_00209230;
extern Sound *D_00209238[5];
extern float D_0021C400[];
extern float D_0021C428[];
extern char D_00224508[];
extern int D_002330A8;
extern char D_002330C0[];
extern Player D_0024C650;

extern void func_12BD50(void *out, void *matrix, float *scale);
extern void func_0872A0(Object *object, Sound *sound, void **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_0367D0(Object *object);
extern void func_0D0928(unsigned char value);
extern void func_036190(Object *object);
extern void func_036388(Object *object);
extern void func_087408(void *voice);
extern void func_083428(Object *object, float time, unsigned int index);
extern void func_1698B8(Object *object, int from, int to);
extern void func_0835F8(Object *object, unsigned int index, float blend, int restart, int loop, float start);
extern void func_036038(Object *object, int *table, int kind);
extern void func_0361F0(Object *object);
extern void func_07EAC0(void *beam, int kind, int first, int second, void *settings);
extern void func_15F828(Object *object);
extern void func_036848(Object *object);
extern void func_160E60(Object *object, int from, int to);
extern void func_160830(Object *object, int state);

static __inline__ void Play(Object *object, int index)
{
    func_0835F8(object, index, 0.15f, 0, 1, 0.0f);
}

static __inline__ void PlaySound(Object *object, Sound *sound, void **voice)
{
    if (sound != 0)
        func_0872A0(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

static __inline__ void Rescale(Object *object, Motion *motion, float *scale)
{
    func_12BD50(object, object, scale);
    if (motion->linked && motion->target != 0)
        func_12BD50(motion->target, motion->target, scale);
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Clear(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void AimPlayer(Player *player, Vec3 *direction)
{
    Copy(&player->aim, direction);
    Copy(&player->goal, direction);
}

static __inline__ float DistanceSquared(Vec3 *a, Vec3 *b)
{
    Vec3 d;

    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

static __inline__ Object *GetMember(Group *group, unsigned char index)
{
    Member *member = &group->members[index];

    return member->object;
}

static __inline__ void SetArms(State *record, int state)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (record->arms[i] != 0)
            func_160E60(record->arms[i], record->arms[i]->state, state);
    }
}

void func_160268(Object *object, unsigned char from, unsigned char to)
{
    Motion *motion;
    State *state;
    unsigned int i;

    if (from == to)
        return;
    motion = object->motion;
    state = object->record;
    if (from == 0) {
        object->pose->speed = 1.0f;
        Rescale(object, motion, D_0021C428);
        object->position.y -= 0.3f;
    } else if (from == 1) {
        PlaySound(object, D_00209238[0], &state->fire_voice);
    }
    switch (to) {
    case 6:
        func_0367D0(object);
        AimPlayer(&D_0024C650, &object->forward);
        func_0D0928(20);
        func_036190(object);
        func_036388(object);
        func_087408(state->fire_voice);
        func_087408(state->hum_voice);
        PlaySound(object, D_00209230, 0);
        Clear(&motion->velocity);
    case 0:
        if (from == 6)
            break;
        func_083428(object, 0.0f, 2);
        object->pose->speed = 0.0f;
        Rescale(object, motion, D_0021C400);
        object->position.y += 0.3f;
        break;
    case 1:
        state->fire_voice = 0;
        if (motion->group != 0) {
            for (i = 0; i < 8; i++) {
                Object *member = GetMember(motion->group, i);

                if (member != 0 && member->state != 0) {
                    if (DistanceSquared(&object->position, &member->position) < 64.0f)
                        func_1698B8(member, member->state, 3);
                }
            }
            motion->group->state = 1;
        }
        Play(object, 3);
        motion->fired = 1;
        func_036038(object, &D_002330A8, 0);
        PlaySound(object, D_0020922C, 0);
        break;
    case 2:
        Play(object, 0);
        func_0361F0(object);
        func_07EAC0(state->beam, 0, 0x44, 0x45, D_00224508);
        break;
    case 4:
        func_07EAC0(state->beam, 4, 0x44, 0x45, D_002330C0);
        Play(object, 2);
        break;
    case 3:
        Play(object, 4);
        func_15F828(object);
        func_036848(object);
        break;
    case 5: {
        State *record = object->record;

        Play(object, 1);
        SetArms(record, 6);
        break;
    }
    }
    func_160830(object, to);
    object->state = to;
}
