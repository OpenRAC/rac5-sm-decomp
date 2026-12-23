/* RAC5 role
 * Symbol: func_05B5A8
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
 *   context. func_05B2B8 draws one object with an offset, a mode and a scale,
 *   func_0EA9E0 turns a vector by a matrix, func_000F30, func_000CD8 and
 *   func_000CE8 read the camera values that func_000F68 and func_000CF8 set.
 *   What the value of D_0014B060 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x05B5A8, LEVEL_21.REL + 0x05B5A8; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x05B5A8 */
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

extern int D_0014B060;
extern Vec3 D_00163600;
extern Vec3 D_00163610;

extern float func_000CD8(void);
extern float func_000CE8(void);
extern void func_000CF8(float near, float far);
extern void func_000D10(void);
extern float func_000F30(void);
extern void func_000F68(float angle);
extern int func_02E9D0(Player *player);
extern void func_02F6D8(void *player);
extern void func_05B2B8(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_060E08(void);
extern void func_081270(int state);
extern void func_081290(int state);
extern void func_081500(int a, unsigned int b, unsigned int c);
extern void func_081520(int enable);
extern void func_082A08(int enable, int mode);
extern void func_082D60(int enable);
extern void func_0EA9E0(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_05B5A8(int pass, Player *player)
{
    int mode = func_02E9D0(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_02F6D8(player);
        func_0EA9E0(&offset, &player->view, &D_00163600);
        angle = func_000F30();
        near = func_000CD8();
        far = func_000CE8();
        func_000F68(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_000CF8(0.05f, 10.0f);
        func_000D10();
        func_060E08();
        func_081270(1);
        func_081520(0);
        func_081500(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_082D60(1);
        if (player->flags & 0x80000000000UL) {
            func_082A08(1, 2);
        } else {
            D_0014B060 = 1;
            func_082A08(1, 1);
        }
        {
            float scale = 1.0f;

            func_081290(9);
            func_05B2B8(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_0EA9E0(&second_offset, &player->view, &D_00163610);
                func_05B2B8(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_081500(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_082A08(1, 2);
            func_081270(9);
            D_0014B060 = 7;
            func_05B2B8(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_0EA9E0(&second_offset, &player->view, &D_00163610);
                func_05B2B8(second, &second_offset, scale, mode);
            }
        }
        func_000F68(angle);
        func_000CF8(near, far);
        func_000D10();
        func_060E08();
    }
}
