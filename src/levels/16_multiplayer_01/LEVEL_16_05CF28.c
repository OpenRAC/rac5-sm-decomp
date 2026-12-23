/* RAC5 role
 * Symbol: func_05CF28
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
 *   context. func_05CC38 draws one object with an offset, a mode and a scale,
 *   func_1043B8 turns a vector by a matrix, func_000FD0, func_000DE8 and
 *   func_000DF8 read the camera values that func_001008 and func_000E08 set.
 *   What the value of D_001A4410 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x05CF28; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x05CF28 */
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

extern int D_001A4410;
extern Vec3 D_001C3BB0;
extern Vec3 D_001C3BC0;

extern float func_000DE8(void);
extern float func_000DF8(void);
extern void func_000E08(float near, float far);
extern void func_000E20(void);
extern float func_000FD0(void);
extern void func_001008(float angle);
extern int func_036478(Player *player);
extern void func_037D78(void *player);
extern void func_05CC38(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_06F320(void);
extern void func_08FBC8(int state);
extern void func_08FBE8(int state);
extern void func_08FE68(int a, unsigned int b, unsigned int c);
extern void func_08FE88(int enable);
extern void func_091370(int enable, int mode);
extern void func_0916C8(int enable);
extern void func_1043B8(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_05CF28(int pass, Player *player)
{
    int mode = func_036478(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_037D78(player);
        func_1043B8(&offset, &player->view, &D_001C3BB0);
        angle = func_000FD0();
        near = func_000DE8();
        far = func_000DF8();
        func_001008(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_000E08(0.05f, 10.0f);
        func_000E20();
        func_06F320();
        func_08FBC8(1);
        func_08FE88(0);
        func_08FE68(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_0916C8(1);
        if (player->flags & 0x80000000000UL) {
            func_091370(1, 2);
        } else {
            D_001A4410 = 1;
            func_091370(1, 1);
        }
        {
            float scale = 1.0f;

            func_08FBE8(9);
            func_05CC38(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_1043B8(&second_offset, &player->view, &D_001C3BC0);
                func_05CC38(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_08FE68(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_091370(1, 2);
            func_08FBC8(9);
            D_001A4410 = 7;
            func_05CC38(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_1043B8(&second_offset, &player->view, &D_001C3BC0);
                func_05CC38(second, &second_offset, scale, mode);
            }
        }
        func_001008(angle);
        func_000E08(near, far);
        func_000E20();
        func_06F320();
    }
}
