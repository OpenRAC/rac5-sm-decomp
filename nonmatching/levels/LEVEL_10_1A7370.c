/* Provisional C reconstruction.
 * LEVEL_10.REL 0x1A7370 384/376 bytes, first differing word +0x28, 81 differing words.
 * Profile pinned, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Review the state load in the first branch delay slot and recover the return and parameter contract for the indirect callback.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Moby Moby;
typedef void (*Notify)(Moby *, int, int, const Vec3 *, Vec4 *, Moby *, float);

typedef struct {
    char pad[0x20];
    Notify notify;
} MobyType;

typedef struct {
    char pad00[4];
    float forward[16];
    float backward[16];
} LocalState;

struct Moby {
    Vec4 direction;
    char pad10[0x30 - 0x10];
    Vec3 position;
    char pad3C[4];
    MobyType *type;
    char pad44[0x58 - 0x44];
    LocalState *state;
};

extern Vec3 D_0022EFB8;
extern float D_0022EFD0[];
extern void func_123D68(Vec3 *, const float *, const Vec3 *);
extern unsigned int func_01BA68(Moby **, int, const Vec3 *, int, int, int, int, float);
extern int func_027B98(void);

void func_1A7370(Moby *moby, int forward)
{
    Vec3 center;
    Moby *nearby[4];
    Vec4 direction;
    unsigned int count;
    unsigned int i;
    MobyType *type;
    int mode;

    if (forward) {
        func_123D68(&center, moby->state->forward, &D_0022EFB8);
    } else {
        func_123D68(&center, moby->state->backward, &D_0022EFB8);
    }
    count = func_01BA68(nearby, 4, &center, 0x129, 0x101, 0xAE3E, 1, 0.5f);
    for (i = 0; i < count; i++) {
        Moby *target = nearby[i];

        if (target->type->notify != 0) {
            if (forward) {
                direction.x = moby->direction.x;
                direction.y = moby->direction.y;
                direction.z = moby->direction.z;
                direction.w = moby->direction.w;
            } else {
                direction.x = -moby->direction.x;
                direction.y = -moby->direction.y;
                direction.z = -moby->direction.z;
                direction.w = 0.0f;
            }
            type = nearby[i]->type;
            mode = func_027B98();
            type->notify(nearby[i], 0, 3, &moby->position, &direction, moby,
                         D_0022EFD0[mode]);
        }
    }
}
