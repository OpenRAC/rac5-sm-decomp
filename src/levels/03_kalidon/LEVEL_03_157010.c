/* RAC5 role
 * Symbol: func_157010
 * Name: UpdateConveyerJunkController
 * Kind: descriptive
 * Subsystem: Level object / Conveyer junk
 * Confidence: high
 * Behavior: Per-frame update of a ConveyerJunkController. When the point
 *   returned by func_01A0B0 is outside the audible volume it stops the group
 *   voice (and, for object 0x5C2D7F1C, the two shared voices) and returns.
 *   Otherwise it starts the group sound when needed; in mode 0 it places the
 *   pieces on consecutive path nodes and selects mode 1 or 2; mode 1 calls the
 *   handler of each active piece while the point is inside the start volume;
 *   mode 2 advances a timer by speed, launches the next piece through
 *   func_157968 and switches to mode 3; mode 3 waits for the pause and returns
 *   to mode 2 with a restart sound. It ends by moving the pieces through
 *   func_1573F8.
 * Evidence: The class callback table names ConveyerJunkController::update.
 *   func_084588 is the point in volume test and the two shared voices are
 *   started through SND_PlayPositionalSound. Mode 2 returns early while the
 *   player position in D_0024FFC0 is inside the blocking volume; the use of
 *   the byte at 0x78 (an angle here) is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x157010; one complete USA placement
 */

/* LEVEL_03.REL:0x157010 */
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

typedef struct TriggerVolume TriggerVolume;
typedef struct Object Object;

typedef struct Path {
    char pad00[4];
    Vec4 *nodes;
} Path;

typedef struct Belt {
    char pad00[4];
    float speed;
} Belt;

typedef struct Sound {
    char pad00[0x14];
    float value_14;
    float value_18;
    float value_1C;
    float value_20;
} Sound;

typedef struct SoundSet {
    Sound *moving;
    Sound *restart;
    void *machine;
} SoundSet;

typedef struct Group {
    Path *path;
    Object *belt;
    TriggerVolume *start;
    TriggerVolume *audible;
    TriggerVolume *ground;
    float speed;
    float pause;
    float interval;
    Object *pieces[12];
    void (*arrived[12])(Object *piece);
    unsigned char turn;
    void *voice;
    unsigned char state[12];
    unsigned char node[12];
    TriggerVolume *blocked;
    unsigned char count;
    unsigned char placed;
    unsigned char first_node;
} Group;

struct Object {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char mode;
    char pad46[0xE];
    void *data;
    char pad58[4];
    unsigned int id;
    char pad60[4];
    int flags;
    char pad68[8];
    float timer;
    char pad74[4];
    unsigned char angle;
};

extern SoundSet D_0021FB04;
extern unsigned int D_0020C638;
extern Object D_0024FFC0;
extern Vec3 D_00237890;
extern Vec3 D_002378A0;
extern void *D_003AE828;
extern void *D_003AE82C;

extern void func_01A0B0(Vec4 *out);
extern int func_084588(const TriggerVolume *volume, const float *point);
extern void func_080918(void *voice);
extern void func_0807B0(Object *object, Sound *sound, void **voice, int a, int b, int c, int d, int e, float f, float g, float h, float i);
extern void func_157968(Object *object);
extern void func_1573F8(Object *object, float time);
extern int SND_PlayPositionalSound(void *sound, const Vec3 *position, float volume, void **voice, unsigned int time) __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline void StopVoice(void **voice)
{
    if (*voice != 0) {
        func_080918(*voice);
        *voice = 0;
    }
}

static inline void PlaySound(Object *object, Sound *sound, void **voice)
{
    if (sound != 0)
        func_0807B0(object, sound, voice, 0, 0, 0, 0, 1, sound->value_14, sound->value_18, sound->value_1C, sound->value_20);
}

static inline const float *Position(const Object *object)
{
    return &object->pos.x;
}

static inline void SetSpeed(Object *belt, float speed)
{
    ((Belt *)belt->data)->speed = speed;
}

void func_157010(Object *object, float time)
{
    Group *group = object->data;
    Vec4 point;
    unsigned int i;
    unsigned int j;

    func_01A0B0(&point);
    if (!func_084588(group->audible, &point.x)) {
        StopVoice(&group->voice);
        if (object->id == 0x5C2D7F1C) {
            StopVoice(&D_003AE828);
            StopVoice(&D_003AE82C);
        }
        return;
    }
    if (group->voice == 0)
        PlaySound(object, D_0021FB04.moving, &group->voice);
    if (object->mode == 0) {
        for (i = 0; i < group->placed; i++) {
            Object *piece = group->pieces[i];

            if (piece == 0)
                break;
            if (group->path != 0) {
                Vec4 *node = &group->path->nodes[i + group->first_node];

                piece->pos.x = node->x;
                piece->pos.y = node->y;
                piece->pos.z = node->z;
                group->state[i] = 2;
                piece->flags &= ~0x20;
                group->node[i] = group->first_node + i;
            }
        }
        if (group->start != 0)
            object->mode = 1;
        else
            object->mode = 2;
    }
    if (object->mode == 1) {
        if (group->start != 0 && func_084588(group->start, &point.x)) {
            for (j = 0; j < group->count; j++) {
                if (group->state[j] != 0 && group->arrived[j] != 0)
                    group->arrived[j](group->pieces[j]);
            }
        }
    } else if (object->mode == 2) {
        if (group->blocked != 0 && func_084588(group->blocked, Position(&D_0024FFC0)))
            return;
        object->timer += group->speed * time;
        if (object->timer >= group->interval) {
            func_157968(object);
            object->timer = 0.0f;
            object->mode = 3;
        }
        object->angle += group->turn;
        if (group->belt != 0)
            SetSpeed(group->belt, group->speed);
    } else {
        object->timer += time;
        if (object->timer >= group->pause) {
            object->mode = 2;
            object->timer = 0.0f;
            PlaySound(object, D_0021FB04.restart, 0);
        }
        if (group->belt != 0)
            SetSpeed(group->belt, 0.0f);
    }
    if (object->id == 0x5C2D7F1C) {
        if (D_003AE828 == 0)
            SND_PlayPositionalSound(D_0021FB04.machine, &D_00237890, 0.0f, &D_003AE828, D_0020C638);
        if (D_003AE82C == 0)
            SND_PlayPositionalSound(D_0021FB04.machine, &D_002378A0, 0.0f, &D_003AE82C, D_0020C638);
    }
    func_1573F8(object, time);
}
