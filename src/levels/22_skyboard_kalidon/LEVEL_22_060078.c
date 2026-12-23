/* RAC5 role
 * Symbol: func_060078
 * Name: DrawHeldItems
 * Kind: descriptive
 * Subsystem: Player / Held items
 * Confidence: medium
 * Behavior: Draw callback for the one or two items that the player holds;
 *   the first argument is not read. It does nothing without a first item, when
 *   the item flag of the player is off or when the item is hidden. Otherwise
 *   it saves the camera angle and both clip distances, sets the angle of the
 *   player and, unless a flag forbids it, clip distances of 0.05 and 10. It
 *   draws the visible items twice with different render states, each moved by
 *   a fixed offset turned into the view of the player, and restores the
 *   camera. Returns nothing.
 * Evidence: The function at LEVEL_01:0x069FC8 queues it with the player as
 *   context. func_05FD88 draws one object with an offset, a mode and a scale,
 *   func_0FDEF8 turns a vector by a matrix, func_001148, func_000F60 and
 *   func_000F70 read the camera values that func_001180 and func_000F80 set.
 *   What the value of D_00155760 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x060078; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x060078 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[4];
    unsigned int flags;
} Animation;

typedef struct {
    char pad00[0x48];
    Animation *animation;
} Object;

typedef struct {
    char pad000[0x5A4];
    Object *item;
    Object *second;
    char pad5AC[0x3B4];
    unsigned long flags;
    char pad968[0x470];
    Matrix view;
    char padE18[0xF0];
    float angle;
    char padF0C[4];
    unsigned long hand_flags;
} Player;

extern int D_00155760;
extern Vec3 D_0016C300;
extern Vec3 D_0016C310;

extern float func_000F60(void);
extern float func_000F70(void);
extern void func_000F80(float near, float far);
extern void func_000F98(void);
extern float func_001148(void);
extern void func_001180(float angle);
extern int func_030058(Player *player);
extern void func_0319C0(void *player);
extern void func_05FD88(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_06EB38(void);
extern void func_08EF88(int state);
extern void func_08EFA8(int state);
extern void func_08F218(int a, unsigned int b, unsigned int c);
extern void func_08F238(int enable);
extern void func_090720(int enable, int mode);
extern void func_090A78(int enable);
extern void func_0FDEF8(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_060078(int pass, Player *player)
{
    int mode = func_030058(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_0319C0(player);
        func_0FDEF8(&offset, &player->view, &D_0016C300);
        angle = func_001148();
        near = func_000F60();
        far = func_000F70();
        func_001180(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_000F80(0.05f, 10.0f);
        func_000F98();
        func_06EB38();
        func_08EF88(1);
        func_08F238(0);
        func_08F218(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_090A78(1);
        if (player->flags & 0x80000000000UL) {
            func_090720(1, 2);
        } else {
            D_00155760 = 1;
            func_090720(1, 1);
        }
        {
            float scale = 1.0f;

            func_08EFA8(9);
            func_05FD88(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_0FDEF8(&second_offset, &player->view, &D_0016C310);
                func_05FD88(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_08F218(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_090720(1, 2);
            func_08EF88(9);
            D_00155760 = 7;
            func_05FD88(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_0FDEF8(&second_offset, &player->view, &D_0016C310);
                func_05FD88(second, &second_offset, scale, mode);
            }
        }
        func_001180(angle);
        func_000F80(near, far);
        func_000F98();
        func_06EB38();
    }
}
