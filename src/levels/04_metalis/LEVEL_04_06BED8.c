/* RAC5 role
 * Symbol: func_06BED8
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
 *   context. func_06BBE8 draws one object with an offset, a mode and a scale,
 *   func_131F20 turns a vector by a matrix, func_0011E0, func_000FF8 and
 *   func_001008 read the camera values that func_001218 and func_001018 set.
 *   What the value of D_0020F8A0 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x06BED8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x06BED8 */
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

extern int D_0020F8A0;
extern Vec3 D_00228800;
extern Vec3 D_00228810;

extern float func_000FF8(void);
extern float func_001008(void);
extern void func_001018(float near, float far);
extern void func_001030(void);
extern float func_0011E0(void);
extern void func_001218(float angle);
extern int func_03B9A8(Player *player);
extern void func_03D800(void *player);
extern void func_06BBE8(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_07F4A8(void);
extern void func_0A5B20(int state);
extern void func_0A5B40(int state);
extern void func_0A5DB0(int a, unsigned int b, unsigned int c);
extern void func_0A5DD0(int enable);
extern void func_0A7320(int enable, int mode);
extern void func_0A7678(int enable);
extern void func_131F20(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_06BED8(int pass, Player *player)
{
    int mode = func_03B9A8(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_03D800(player);
        func_131F20(&offset, &player->view, &D_00228800);
        angle = func_0011E0();
        near = func_000FF8();
        far = func_001008();
        func_001218(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_001018(0.05f, 10.0f);
        func_001030();
        func_07F4A8();
        func_0A5B20(1);
        func_0A5DD0(0);
        func_0A5DB0(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_0A7678(1);
        if (player->flags & 0x80000000000UL) {
            func_0A7320(1, 2);
        } else {
            D_0020F8A0 = 1;
            func_0A7320(1, 1);
        }
        {
            float scale = 1.0f;

            func_0A5B40(9);
            func_06BBE8(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_131F20(&second_offset, &player->view, &D_00228810);
                func_06BBE8(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_0A5DB0(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_0A7320(1, 2);
            func_0A5B20(9);
            D_0020F8A0 = 7;
            func_06BBE8(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_131F20(&second_offset, &player->view, &D_00228810);
                func_06BBE8(second, &second_offset, scale, mode);
            }
        }
        func_001218(angle);
        func_001018(near, far);
        func_001030();
        func_07F4A8();
    }
}
