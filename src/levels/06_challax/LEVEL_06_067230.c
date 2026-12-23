/* RAC5 role
 * Symbol: func_067230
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
 *   context. func_066F40 draws one object with an offset, a mode and a scale,
 *   func_11C250 turns a vector by a matrix, func_0013D8, func_0011F0 and
 *   func_001200 read the camera values that func_001410 and func_001210 set.
 *   What the value of D_001E52E0 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x067230; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x067230 */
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

extern int D_001E52E0;
extern Vec3 D_001FDD00;
extern Vec3 D_001FDD10;

extern float func_0011F0(void);
extern float func_001200(void);
extern void func_001210(float near, float far);
extern void func_001228(void);
extern float func_0013D8(void);
extern void func_001410(float angle);
extern int func_036B58(Player *player);
extern void func_038528(void *player);
extern void func_066F40(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_075C28(void);
extern void func_09B0E0(int state);
extern void func_09B100(int state);
extern void func_09B370(int a, unsigned int b, unsigned int c);
extern void func_09B390(int enable);
extern void func_09C8E0(int enable, int mode);
extern void func_09CC38(int enable);
extern void func_11C250(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_067230(int pass, Player *player)
{
    int mode = func_036B58(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_038528(player);
        func_11C250(&offset, &player->view, &D_001FDD00);
        angle = func_0013D8();
        near = func_0011F0();
        far = func_001200();
        func_001410(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_001210(0.05f, 10.0f);
        func_001228();
        func_075C28();
        func_09B0E0(1);
        func_09B390(0);
        func_09B370(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_09CC38(1);
        if (player->flags & 0x80000000000UL) {
            func_09C8E0(1, 2);
        } else {
            D_001E52E0 = 1;
            func_09C8E0(1, 1);
        }
        {
            float scale = 1.0f;

            func_09B100(9);
            func_066F40(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_11C250(&second_offset, &player->view, &D_001FDD10);
                func_066F40(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_09B370(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_09C8E0(1, 2);
            func_09B0E0(9);
            D_001E52E0 = 7;
            func_066F40(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_11C250(&second_offset, &player->view, &D_001FDD10);
                func_066F40(second, &second_offset, scale, mode);
            }
        }
        func_001410(angle);
        func_001210(near, far);
        func_001228();
        func_075C28();
    }
}
