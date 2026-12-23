/* RAC5 role
 * Symbol: func_068DF8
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
 *   context. func_068B08 draws one object with an offset, a mode and a scale,
 *   func_123F28 turns a vector by a matrix, func_001400, func_001218 and
 *   func_001228 read the camera values that func_001438 and func_001238 set.
 *   What the value of D_0020EA60 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x068DF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x068DF8 */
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

extern int D_0020EA60;
extern Vec3 D_00227D80;
extern Vec3 D_00227D90;

extern float func_001218(void);
extern float func_001228(void);
extern void func_001238(float near, float far);
extern void func_001250(void);
extern float func_001400(void);
extern void func_001438(float angle);
extern int func_0385A0(Player *player);
extern void func_03A0C0(void *player);
extern void func_068B08(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_07BE28(void);
extern void func_0A0690(int state);
extern void func_0A06B0(int state);
extern void func_0A0920(int a, unsigned int b, unsigned int c);
extern void func_0A0940(int enable);
extern void func_0A1E90(int enable, int mode);
extern void func_0A21E8(int enable);
extern void func_123F28(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_068DF8(int pass, Player *player)
{
    int mode = func_0385A0(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_03A0C0(player);
        func_123F28(&offset, &player->view, &D_00227D80);
        angle = func_001400();
        near = func_001218();
        far = func_001228();
        func_001438(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_001238(0.05f, 10.0f);
        func_001250();
        func_07BE28();
        func_0A0690(1);
        func_0A0940(0);
        func_0A0920(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_0A21E8(1);
        if (player->flags & 0x80000000000UL) {
            func_0A1E90(1, 2);
        } else {
            D_0020EA60 = 1;
            func_0A1E90(1, 1);
        }
        {
            float scale = 1.0f;

            func_0A06B0(9);
            func_068B08(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_123F28(&second_offset, &player->view, &D_00227D90);
                func_068B08(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_0A0920(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_0A1E90(1, 2);
            func_0A0690(9);
            D_0020EA60 = 7;
            func_068B08(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_123F28(&second_offset, &player->view, &D_00227D90);
                func_068B08(second, &second_offset, scale, mode);
            }
        }
        func_001438(angle);
        func_001238(near, far);
        func_001250();
        func_07BE28();
    }
}
