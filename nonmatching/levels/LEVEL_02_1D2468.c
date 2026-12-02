typedef struct Actor Actor;
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char pad_00[0x10];
    float motion_x, motion_z;
    unsigned char pad_18[8];
    float speed, target_speed;
    unsigned char pad_28[7];
    unsigned char collision_mode;
} Steering;

typedef struct {
    unsigned char pad_00[0x120];
    unsigned short handle;
    unsigned char pad_122;
    unsigned char pool_index;
    unsigned char pad_124[0x40];
    Actor *linked;
    Actor *spawned;
    unsigned char pad_16C[4];
    unsigned char active;
    unsigned char pad_171;
    unsigned char submode;
} Runtime;

typedef struct {
    unsigned char pad_00[8];
    unsigned short flags;
    unsigned char pad_0A[6];
} CollisionRecord;

typedef struct {
    unsigned char pad_00[0x64];
    CollisionRecord *slots;
} CollisionPool;

typedef struct {
    unsigned char pad_00[0x24];
    unsigned int key;
    unsigned char pad_28[0x1C];
} Template;

typedef struct {
    unsigned char pad_00[0x34];
    Template *entries;
    unsigned int count;
} TemplateDirectory;

struct Actor {
    Vec4 direction;
    unsigned char pad_10[0x20];
    Vec4 position;
    unsigned char pad_40[5];
    unsigned char mode;
    unsigned char submode;
    unsigned char pad_47[0xD];
    Steering *steering;
    Runtime *runtime;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned char pad_68[8];
    float timer;
};

typedef struct {
    Vec4 direction;
    unsigned char pad_10[0x20];
    Vec4 position;
    unsigned char pad_40[0x920];
    unsigned long long flags;
} Reference;

extern TemplateDirectory *D_0021BD50;
extern Actor *D_0021DE0C;
extern Reference D_0024C650;
extern CollisionPool D_00246BF8[];
extern float D_0023FCF8;

extern int rand(void);
extern float sqrtf(float value);
extern void func_083428(Actor *actor, float blend, unsigned int animation);
extern void func_0835F8(Actor *actor, unsigned int animation, float blend,
                         int flags, int repeat, float rate);
extern int func_083710(Actor *actor);
extern Actor *func_082E40(Template *entry, int key, Actor *actor, int flags);
extern void func_1805A0(Actor *actor);
extern int func_032818(Steering *steering, float *target, int position);
extern unsigned char func_033F80(unsigned char *steering, float *target,
                                 int position, int flags);

void func_1D2468(Actor *actor, unsigned char old_mode, unsigned char mode)
{
    Steering *steering;
    Runtime *runtime;
    unsigned int animation;

    if (old_mode == mode)
        return;

    steering = actor->steering;
    runtime = actor->runtime;
    if (old_mode == 2) {
        steering->motion_x = 0.0f;
        steering->motion_z = 0.0f;
    }

    switch (mode) {
    case 0:
        actor->flags &= ~0x20u;
        func_083428(actor, 0.0f, 10);
        break;
    case 1:
        animation = 4;
        goto select_animation;
    case 2:
        steering->speed = 0.0f;
        steering->target_speed = 0.0f;
        steering->motion_x = 0.0f;
        steering->motion_z = 0.0f;
        func_0835F8(actor, 5, 0.15f, 0, 1, steering->speed);
        break;
    case 3:
        actor->timer = (float)(rand() % 30 + 30);
        steering->speed = 0.0f;
        steering->target_speed = 0.0f;
        steering->motion_x = 0.0f;
        steering->motion_z = 0.0f;
        func_0835F8(actor, 1, 0.15f, 0, 1, steering->speed);
        break;
    case 4:
        animation = (rand() & 1) | 2;
        goto select_animation;
    case 5: {
        const float *speed;
        runtime->active = 1;
        speed = steering->speed < D_0023FCF8 ? &steering->speed : &D_0023FCF8;
        steering->speed = *speed;
        break;
    }
    case 6:
        runtime->active = 1;
        break;
    case 7:
        if (func_083710(actor) != 8)
            func_0835F8(actor, 8, 0.15f, 0, 1, 0.0f);
        runtime->linked->submode |= 2;
        break;
    case 8:
        D_0024C650.flags |= 0x40000000000ULL;
        animation = (rand() & 1) != 0 ? 6 : 7;
        goto select_animation;
    case 9: {
        TemplateDirectory *directory = D_0021BD50;
        Template *entry = 0;
        unsigned int i;
        for (i = 0; i < directory->count; ++i) {
            if (directory->entries[i].key == 0x69657FF4) {
                entry = &directory->entries[i];
                break;
            }
        }
        runtime->spawned = entry == 0 ? 0 : func_082E40(entry, 0x6ED845E1, actor, 0xFF);
        /* Fall through to clear the linked actor's flag. */
    }
    case 10:
        runtime->linked->submode &= (unsigned char)~2;
        if (old_mode != 9)
            func_1805A0(runtime->linked);
        if (D_0021DE0C == actor)
            D_0021DE0C = 0;
        actor->flags |= 0x20;
        if (runtime->handle != 0xFFFF)
            D_00246BF8[runtime->pool_index].slots[runtime->handle].flags = 0x20;
        break;
    case 11:
        if (D_0021DE0C == actor) {
            D_0021DE0C = 0;
            D_0024C650.flags |= 0x40000000000ULL;
        }
        if (runtime->linked != 0) {
            runtime->linked->submode &= (unsigned char)~2;
            runtime->linked = 0;
        }
        animation = 0;
        goto select_animation;
    case 12:
        runtime->submode = 0;
        animation = 9;
        goto select_animation;
    case 13: {
        float x = actor->position.x - D_0024C650.position.x;
        float z = actor->position.z - D_0024C650.position.z;
        float inverse = 1.0f / sqrtf(x * x + z * z);
        float dx, dz;
        Vec4 target;

        x *= inverse;
        z *= inverse;
        dx = z;
        dz = -x;
        if ((0.0f <= x * D_0024C650.direction.x + z * D_0024C650.direction.z) !=
            (0.0f <= dx * D_0024C650.direction.x + dz * D_0024C650.direction.z)) {
            dx = -z;
            dz = x;
        }

        target = actor->position;
        target.x += dx * 1.5f;
        target.z += dz * 1.5f;
        if (steering->collision_mode == 0) {
            if (func_032818(steering, &target.x, (int)&actor->position) == 0) {
                target.x = actor->position.x + dx * -1.5f;
                target.z = actor->position.z + dz * -1.5f;
                func_032818(steering, &target.x, (int)&actor->position);
            }
        } else if (func_033F80((unsigned char *)steering, &target.x,
                               (int)&actor->position, 0) == 0) {
            target.x = actor->position.x + dx * -1.5f;
            target.z = actor->position.z + dz * -1.5f;
            func_033F80((unsigned char *)steering, &target.x, (int)&actor->position, 0);
        }
        animation = 8;
        goto select_animation;
    }
    default:
        break;
    }
    actor->mode = mode;
    return;

select_animation:
    func_0835F8(actor, animation, 0.15f, 0, 1, 0.0f);
    actor->mode = mode;
}

/*
 * USA LEVEL_02.REL 0x1D2468 to 0x1D2AB4 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1440 of 1612 code bytes, 401 differing words, first at +0x0.
 * Packed switch table has 14 differing words, first at +0x0.
 * Resolve local symbols at each placement and recover the first rand and square-root fallback scheduling.
 */
