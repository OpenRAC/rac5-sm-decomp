/* RAC5 role
 * Symbol: func_063AC0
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
 *   context. func_0637D0 draws one object with an offset, a mode and a scale,
 *   func_11B8D8 turns a vector by a matrix, func_0011E0, func_000FF8 and
 *   func_001008 read the camera values that func_001218 and func_001018 set.
 *   What the value of D_001C7060 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x063AC0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x063AC0 */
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

extern int D_001C7060;
extern Vec3 D_001DFC00;
extern Vec3 D_001DFC10;

extern float func_000FF8(void);
extern float func_001008(void);
extern void func_001018(float near, float far);
extern void func_001030(void);
extern float func_0011E0(void);
extern void func_001218(float angle);
extern int func_033458(Player *player);
extern void func_034EA8(void *player);
extern void func_0637D0(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_076728(void);
extern void func_09A188(int state);
extern void func_09A1A8(int state);
extern void func_09A418(int a, unsigned int b, unsigned int c);
extern void func_09A438(int enable);
extern void func_09B988(int enable, int mode);
extern void func_09BCE0(int enable);
extern void func_11B8D8(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_063AC0(int pass, Player *player)
{
    int mode = func_033458(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_034EA8(player);
        func_11B8D8(&offset, &player->view, &D_001DFC00);
        angle = func_0011E0();
        near = func_000FF8();
        far = func_001008();
        func_001218(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_001018(0.05f, 10.0f);
        func_001030();
        func_076728();
        func_09A188(1);
        func_09A438(0);
        func_09A418(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_09BCE0(1);
        if (player->flags & 0x80000000000UL) {
            func_09B988(1, 2);
        } else {
            D_001C7060 = 1;
            func_09B988(1, 1);
        }
        {
            float scale = 1.0f;

            func_09A1A8(9);
            func_0637D0(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_11B8D8(&second_offset, &player->view, &D_001DFC10);
                func_0637D0(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_09A418(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_09B988(1, 2);
            func_09A188(9);
            D_001C7060 = 7;
            func_0637D0(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_11B8D8(&second_offset, &player->view, &D_001DFC10);
                func_0637D0(second, &second_offset, scale, mode);
            }
        }
        func_001218(angle);
        func_001018(near, far);
        func_001030();
        func_076728();
    }
}
