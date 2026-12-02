/* USA LEVEL_08.REL scene-state transition. */
/* The pinned GCC link first differs at +0x08. Revisit register lifetimes
 * across the previous-state cleanup and the next-state switch.
 */
typedef struct Actor Actor;
typedef struct Voice Voice;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float rows[4][4];
} Matrix;

typedef struct {
    unsigned char reserved00[0x14];
    float gain, pitch, range, falloff;
} SoundParams;

typedef struct {
    Actor *anchor;
    unsigned char reserved04[0x0c];
    char *linked_record;
    unsigned char reserved14[4];
    Actor *linked_actor;
} SceneLinks;

typedef struct {
    unsigned char reserved00[0xfe];
    unsigned short signal;
    unsigned char reserved100[2];
    unsigned char signal_pending;
    unsigned char reserved103[0x0d];
    unsigned int field_110;
    unsigned char reserved114[0x88];
    Voice *voice_19c;
    unsigned char phase_1a0;
    unsigned char reserved1a1[0x3b];
    Actor *spawned[7];
    unsigned char reserved1f8[0x1a0];
    Actor *animated;
    Voice *voice_39c;
    Voice *voice_3a0;
    unsigned char reserved3a4[0x24];
    unsigned char animation_phase;
    unsigned char reserved3c9;
    unsigned char spawned_ready;
} SceneState;

struct Actor {
    unsigned char reserved00[0x30];
    Vec3 position;
    unsigned char reserved3c[9];
    unsigned char state, status;
    unsigned char reserved47;
    float *pose;
    unsigned char reserved4c[8];
    SceneLinks *links;
    SceneState *scene;
    unsigned char reserved5c[8];
    unsigned int flags;
    unsigned char reserved68[8];
    float distance;
};

typedef struct {
    unsigned char reserved00[0x100];
    unsigned short state;
    unsigned char reserved102[0x85e];
    unsigned long long flags_960, flags_968;
    unsigned char reserved970[0x5a0];
    unsigned long long flags_f10;
    unsigned char reservedf18[0xd0];
    void (*position_callback)(float *);
} SceneOwner;

typedef struct {
    unsigned char reserved00[0x24];
    unsigned int id;
    unsigned char reserved28[0x1c];
} ClassEntry;

typedef struct {
    unsigned char reserved00[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassTable;

extern SceneOwner D_002843D0;
extern unsigned char D_0023CB40;
extern float D_00284408;
extern int D_00251BD0, D_00251BD4, D_00251BD8;
extern const Matrix D_00261A40;
extern const Vec3 D_0026F558;
extern SoundParams *D_003E7BA0[7];
extern ClassTable *D_0024FC50;

extern void func_027038(int, int, int, int, int, int, int);
extern void func_1B4208(void);
extern void func_1B4228(void);
extern void func_1B4230(Actor *);
extern void func_1B4250(Actor *);
extern void func_1B4270(Actor *);
extern void func_1B3528(float *);
extern void func_178428(char *, unsigned char);
extern void func_178460(char *, unsigned char);
extern void func_16F3F0(Actor *);
extern void func_16F600(Actor *, Vec3 *);
extern int func_0703C8(void *);
extern void func_070288(void *, int);
extern void func_1B36E8(Vec3 *);
extern void func_088940(Actor *, SoundParams *, Voice **, int, int, int,
                        unsigned char, int, float, float, float, float);
extern void func_088AA8(char *);
extern void func_084AC8(Actor *, float, unsigned int);
extern void func_084C98(Actor *, int, int, int, float, float);
extern Actor *func_0844E0(ClassEntry *, unsigned int, int, int);
extern void func_051010(SceneOwner *, const Matrix *);
extern void func_003C08(int);
extern void func_026EE0(void);
extern void func_1B51A0(Actor *, unsigned char);
extern void func_1897A0(char *);

static inline void play_scene_sound(Actor *actor, SoundParams *sound, Voice **slot)
{
    if (sound)
        func_088940(actor, sound, slot, 0, 0, 0, 0, 1, sound->gain, sound->pitch,
                    sound->range, sound->falloff);
}

void func_1B22A0(Actor *actor, int previous, int next)
{
    SceneLinks *links = actor->links;
    SceneState *scene = actor->scene;
    Vec3 position;
    Matrix transform;
    unsigned int i, j;

    if (previous == 4) {
        D_002843D0.flags_968 &= ~0x20ULL;
        D_002843D0.flags_960 &= ~0x0400000000000000ULL;
        D_002843D0.flags_f10 &= ~0x20ULL;
        D_0023CB40 = 0;
    } else if (previous == 2) {
        D_002843D0.flags_960 &= ~0x0300000000000000ULL;
    } else if (previous == 6) {
        actor->flags &= ~0x20U;
    }

    switch (next) {
    case 1:
        func_027038(3, 0, (int)func_1B4230, (int)func_1B4208, (int)actor, D_00251BD0, 1);
        func_178428(links->linked_record, 1);
        links->linked_actor->flags |= 0x10U;
        break;
    case 2: {
        Actor *anchor;

        D_0023CB40 = 1;
        links->linked_actor->flags |= 0x10U;
        actor->flags &= ~0x20U;
        anchor = links->anchor;
        func_16F3F0(anchor);
        func_16F600(anchor, &position);
        actor->position = position;
        actor->status = 0;
        actor->position.x += 5.0f;
        actor->position.y += 10.0f;
        actor->position.z -= 20.0f;
        scene->phase_1a0 = 15;
        D_002843D0.flags_960 |= 0x0700000000000000ULL;
        D_002843D0.flags_968 |= 0x20ULL;
        D_002843D0.flags_f10 |= 0x20ULL;
        if (func_0703C8(&D_002843D0))
            func_070288(&D_002843D0, 1);
        position.z += 27.0f;
        func_1B36E8(&position);
        play_scene_sound(actor, D_003E7BA0[0], &scene->voice_39c);
        play_scene_sound(actor, D_003E7BA0[1], &scene->voice_19c);
        break;
    }
    case 3:
        actor->flags &= ~0x20U;
        func_178460(links->linked_record, 1);
        func_16F600(links->anchor, &position);
        actor->position = position;
        actor->position.y += 10.0f;
        actor->position.z = D_00284408 - 60.0f;
        scene->animation_phase = 6;
        func_084AC8(actor, 0.0f, 6);
        position.z += 27.0f;
        actor->distance = 45.0f;
        func_1B36E8(&position);
        break;
    case 4:
        func_027038(4, 0, (int)func_1B4250, (int)func_1B4228, (int)actor, D_00251BD4, 1);
        func_178460(links->linked_record, 1);
        scene = actor->scene;
        if (!scene->spawned_ready) {
            for (i = 0; i < 7; ++i) {
                ClassEntry *entries = D_0024FC50->entries;
                unsigned int count = D_0024FC50->count;

                for (j = 0; j < count; ++j) {
                    if (entries[j].id == 0x75caa72cU)
                        break;
                }
                scene->spawned[i] = j == count ? 0 :
                    func_0844E0(&entries[j], 0x75caa72cU, 0, 255);
            }
            scene->spawned_ready = 1;
            play_scene_sound(actor, D_003E7BA0[6], &scene->voice_3a0);
        }
        D_002843D0.position_callback = func_1B3528;
        break;
    case 5:
    case 7:
        if ((unsigned int)(D_002843D0.state - 40) >= 12)
            func_026EE0();
        break;
    case 6:
        if ((unsigned int)(D_002843D0.state - 40) >= 12) {
            func_027038(1, 0, (int)func_1B4270, (int)func_1B4228, (int)actor, D_00251BD8, 1);
            func_178428(links->linked_record, 1);
            transform = D_00261A40;
            transform.rows[3][0] = D_0026F558.x;
            transform.rows[3][1] = D_0026F558.y;
            transform.rows[3][2] = D_0026F558.z;
            func_051010(&D_002843D0, &transform);
            scene->field_110 = 0;
            actor->distance = 900.0f;
            actor->flags |= 0x20U;
            func_003C08(1);
        }
        break;
    case 8:
        actor->distance = 22.0f;
        func_1B51A0(scene->animated, 2);
        actor->status = 0;
        if (scene->animation_phase == 4) {
            scene->animation_phase = 3;
            func_084C98(actor, 3, 0, 1, 0.15f, 0.0f);
            actor->pose[2] = 2.0f;
        }
        break;
    case 9:
        scene->signal = 22;
        scene->signal_pending = 0;
        if (scene->animation_phase == 2) {
            scene->animation_phase = 5;
            play_scene_sound(actor, D_003E7BA0[3], 0);
            func_084C98(actor, scene->animation_phase, 0, 1, 0.15f, 0.0f);
            actor->pose[2] = 2.0f;
            scene = actor->scene;
            if (scene->spawned_ready) {
                for (i = 0; i < 7; ++i) {
                    func_1897A0((char *)scene->spawned[i]);
                    scene->spawned[i] = 0;
                }
                scene->spawned_ready = 0;
                if (scene->voice_3a0) {
                    func_088AA8((char *)scene->voice_3a0);
                    scene->voice_3a0 = 0;
                }
            }
        }
        break;
    case 10:
        func_1B51A0(scene->animated, 1);
        actor->distance = 22.0f;
        if (scene->animation_phase == 4) {
            actor->status = 0;
            scene->animation_phase = 3;
            func_084C98(actor, 3, 0, 1, 0.15f, 0.0f);
            actor->pose[2] = 2.0f;
        } else {
            actor->status = 1;
        }
        break;
    default:
        break;
    }
    actor->state = next;
}
