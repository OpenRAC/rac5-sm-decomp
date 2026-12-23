/* RAC5 role
 * Symbol: func_0692A0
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
 *   context. func_068FB0 draws one object with an offset, a mode and a scale,
 *   func_123C30 turns a vector by a matrix, func_001168, func_000F80 and
 *   func_000F90 read the camera values that func_0011A0 and func_000FA0 set.
 *   What the value of D_001FF3E0 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0692A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0692A0 */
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

extern int D_001FF3E0;
extern Vec3 D_00217E00;
extern Vec3 D_00217E10;

extern float func_000F80(void);
extern float func_000F90(void);
extern void func_000FA0(float near, float far);
extern void func_000FB8(void);
extern float func_001168(void);
extern void func_0011A0(float angle);
extern int func_038B18(Player *player);
extern void func_03A4E8(void *player);
extern void func_068FB0(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_07C660(void);
extern void func_0A1A28(int state);
extern void func_0A1A48(int state);
extern void func_0A1CB8(int a, unsigned int b, unsigned int c);
extern void func_0A1CD8(int enable);
extern void func_0A3228(int enable, int mode);
extern void func_0A3580(int enable);
extern void func_123C30(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_0692A0(int pass, Player *player)
{
    int mode = func_038B18(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_03A4E8(player);
        func_123C30(&offset, &player->view, &D_00217E00);
        angle = func_001168();
        near = func_000F80();
        far = func_000F90();
        func_0011A0(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_000FA0(0.05f, 10.0f);
        func_000FB8();
        func_07C660();
        func_0A1A28(1);
        func_0A1CD8(0);
        func_0A1CB8(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_0A3580(1);
        if (player->flags & 0x80000000000UL) {
            func_0A3228(1, 2);
        } else {
            D_001FF3E0 = 1;
            func_0A3228(1, 1);
        }
        {
            float scale = 1.0f;

            func_0A1A48(9);
            func_068FB0(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_123C30(&second_offset, &player->view, &D_00217E10);
                func_068FB0(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_0A1CB8(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_0A3228(1, 2);
            func_0A1A28(9);
            D_001FF3E0 = 7;
            func_068FB0(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_123C30(&second_offset, &player->view, &D_00217E10);
                func_068FB0(second, &second_offset, scale, mode);
            }
        }
        func_0011A0(angle);
        func_000FA0(near, far);
        func_000FB8();
        func_07C660();
    }
}
