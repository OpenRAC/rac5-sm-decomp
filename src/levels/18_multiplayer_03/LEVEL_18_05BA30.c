/* RAC5 role
 * Symbol: func_05BA30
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
 *   context. func_05B740 draws one object with an offset, a mode and a scale,
 *   func_102C80 turns a vector by a matrix, func_001040, func_000E58 and
 *   func_000E68 read the camera values that func_001078 and func_000E78 set.
 *   What the value of D_001A5890 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x05BA30; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x05BA30 */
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

extern int D_001A5890;
extern Vec3 D_001C5130;
extern Vec3 D_001C5140;

extern float func_000E58(void);
extern float func_000E68(void);
extern void func_000E78(float near, float far);
extern void func_000E90(void);
extern float func_001040(void);
extern void func_001078(float angle);
extern int func_034D48(Player *player);
extern void func_036608(void *player);
extern void func_05B740(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_06E9E8(void);
extern void func_08EBE0(int state);
extern void func_08EC00(int state);
extern void func_08EE78(int a, unsigned int b, unsigned int c);
extern void func_08EE98(int enable);
extern void func_090380(int enable, int mode);
extern void func_0906D8(int enable);
extern void func_102C80(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_05BA30(int pass, Player *player)
{
    int mode = func_034D48(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_036608(player);
        func_102C80(&offset, &player->view, &D_001C5130);
        angle = func_001040();
        near = func_000E58();
        far = func_000E68();
        func_001078(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_000E78(0.05f, 10.0f);
        func_000E90();
        func_06E9E8();
        func_08EBE0(1);
        func_08EE98(0);
        func_08EE78(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_0906D8(1);
        if (player->flags & 0x80000000000UL) {
            func_090380(1, 2);
        } else {
            D_001A5890 = 1;
            func_090380(1, 1);
        }
        {
            float scale = 1.0f;

            func_08EC00(9);
            func_05B740(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_102C80(&second_offset, &player->view, &D_001C5140);
                func_05B740(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_08EE78(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_090380(1, 2);
            func_08EBE0(9);
            D_001A5890 = 7;
            func_05B740(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_102C80(&second_offset, &player->view, &D_001C5140);
                func_05B740(second, &second_offset, scale, mode);
            }
        }
        func_001078(angle);
        func_000E78(near, far);
        func_000E90();
        func_06E9E8();
    }
}
