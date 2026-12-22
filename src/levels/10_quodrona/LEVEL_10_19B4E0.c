/* RAC5 role
 * Symbol: func_19B4E0
 * Name: SetBossState
 * Kind: inferred
 * Subsystem: Moby / Boss
 * Confidence: medium
 * Behavior: Changes the state of a boss: installs or removes a camera
 *   callback, creates or removes two linked objects and starts the animation
 *   of the new state.
 * Evidence: It calls func_1D3AD0 (StartPathRecord). Its case table has 7
 *   entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19B4E0; one complete USA placement
 */

/* LEVEL_10.REL:0x19B4E0 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

struct Moby;

struct Class {
    char pad00[0xC];
    struct Moby *mobys;
    char pad10[0x14];
    unsigned int id;
    char pad28[8];
    unsigned int count;
    char pad34[0x10];
};

struct Level {
    char pad00[0x34];
    struct Class *classes;
    unsigned int count;
};

struct Node {
    struct Node *next;
    char pad04[0x10];
    struct Node **previous;
};

struct Matrix {
    float m[16];
};

struct Vars {
    int target;
};

struct Data {
    char pad00[0x80];
    struct Vec velocity;
    struct Vec spin;
    unsigned char scene;
    char pad99[3];
    char path[0xC];
    struct Node node;
    struct Matrix *hand;
    struct Moby *firstObject;
    char padC8[4];
    struct Moby *secondObject;
    int power;
    struct Vec offset;
    struct Vec from;
    struct Vec beam;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
    char pad74[0xC];
};

extern char D_0023E540[];
extern struct Level *D_0020F9F0;
extern struct {
    struct Sound *sound;
} D_003A02D8;
extern void D_00001100(void);
extern void D_00002DB8(void);
extern int func_0699B0(void *hero);
extern void func_069870(void *hero, int flag);
extern void func_19BF68(struct Moby *moby, int reset);
extern void func_000E18(int system, void (*update)(void), void *context);
extern void func_07CCA0(struct Moby *moby, int notify);
extern void func_1D3AD0(void *path, struct Moby *moby, int target);
extern void func_19B498(struct Moby *moby, int animation, float blend);
extern void func_123D68(struct Vec *out, struct Matrix *matrix, struct Vec *v);
extern struct Moby *func_1BBE80(struct Vec *beam, struct Vec *from);
extern void func_081000(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern struct Moby *func_1BBF60(struct Vec *beam, struct Vec *from, int power);
extern void func_19C688(struct Moby *moby);
extern void func_03ACA0(void *value);

static inline void PlaySound(struct Moby *moby, struct Sound *sound)
{
    if (sound != 0) {
        func_081000(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline struct Class *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0020F9F0->count; i++) {
        if (D_0020F9F0->classes[i].id == id) {
            return &D_0020F9F0->classes[i];
        }
    }
    return 0;
}

static inline void ShowAll(unsigned int id)
{
    struct Class *type = FindClass(id);
    unsigned int i;

    for (i = 0; i < type->count; i++) {
        type->mobys[i].flags &= ~0x20;
    }
}

static inline void Remove(struct Moby **moby)
{
    if (*moby != 0) {
        func_07CCA0(*moby, 1);
    }
    *moby = 0;
}

static inline void Unlink(struct Node *node)
{
    if (node->previous != 0) {
        *node->previous = node->next;
        if (node->next != 0) {
            node->next->previous = node->previous;
        }
        node->previous = 0;
    }
}

void func_19B4E0(struct Moby *moby, unsigned char state)
{
    struct Data *data = moby->data;
    struct Vars *vars = moby->vars;

    switch (moby->state) {
    case 1:
        moby->flags &= ~0x200000;
        moby->flags &= ~0x20;
        if (func_0699B0(D_0023E540) != 0) {
            func_069870(D_0023E540, 1);
        }
        func_19BF68(moby, 1);
        func_000E18(0, D_00001100, data);
        data->scene = 1;
        ShowAll(0x18830E50);
        break;
    case 3:
        Remove(&data->firstObject);
        Remove(&data->secondObject);
        if (state != 3) {
            data->hand = 0;
        }
        break;
    }
    switch (state) {
    case 1:
        data->velocity.x = 0.0f;
        data->velocity.y = 0.0f;
        data->velocity.z = 0.0f;
        data->spin.x = 0.0f;
        data->spin.y = 0.0f;
        data->spin.z = 0.0f;
        func_1D3AD0(data->path, moby, vars->target);
        data->hand = 0;
        moby->flags |= 0x20;
        func_19B498(moby, 0, 0.15f);
        break;
    case 2:
        data->hand = 0;
        func_19B498(moby, 22, 0.15f);
        break;
    case 3:
        if (data->hand != 0) {
            ((struct Moby *)data->hand)->flags |= 0x200000;
            func_123D68(&data->from, data->hand, &data->offset);
            data->firstObject = func_1BBE80(&data->beam, &data->from);
            PlaySound(moby, D_003A02D8.sound);
            data->secondObject = func_1BBF60(&data->beam, &data->from, data->power);
        }
        func_19B498(moby, 23, 0.15f);
        moby->timer = 30.0f;
        break;
    case 4:
        Unlink(&data->node);
        func_19C688(moby);
        func_19B498(moby, 20, 0.15f);
        break;
    case 5:
        func_03ACA0((void *)44);
        func_19B498(moby, 0, 0.15f);
        break;
    case 6:
        moby->flags &= ~0x200000;
        break;
    case 7:
        func_000E18(0, D_00002DB8, 0);
        data->scene = 0;
        break;
    }
    moby->state = state;
}
