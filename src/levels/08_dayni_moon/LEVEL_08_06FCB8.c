/* RAC5 role
 * Symbol: func_06FCB8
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
 *   context. func_06F9C8 draws one object with an offset, a mode and a scale,
 *   func_136FD0 turns a vector by a matrix, func_0013D8, func_0011F0 and
 *   func_001200 read the camera values that func_001410 and func_001210 set.
 *   What the value of D_0023F2A0 selects and why two passes are needed is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x06FCB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x06FCB8 */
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

extern int D_0023F2A0;
extern Vec3 D_00258B00;
extern Vec3 D_00258B10;

extern float func_0011F0(void);
extern float func_001200(void);
extern void func_001210(float near, float far);
extern void func_001228(void);
extern float func_0013D8(void);
extern void func_001410(float angle);
extern int func_03F430(Player *player);
extern void func_040F08(void *player);
extern void func_06F9C8(const Object *object, const Vec3 *offset, float scale, int mode);
extern void func_083FB8(void);
extern void func_0AB208(int state);
extern void func_0AB228(int state);
extern void func_0AB498(int a, unsigned int b, unsigned int c);
extern void func_0AB4B8(int enable);
extern void func_0ACA08(int enable, int mode);
extern void func_0ACD60(int enable);
extern void func_136FD0(Vec3 *out, const Matrix *matrix, const Vec3 *vector);

#define VISIBLE(object) (((unsigned char)(player->hand_flags >> 2) & 1) && !((object)->animation->flags & 0x80))

void func_06FCB8(int pass, Player *player)
{
    int mode = func_03F430(player);
    Object *item = player->item;
    Object *second = player->second;
    Vec3 offset;
    Vec3 second_offset;
    float angle;
    float near;
    float far;

    if (item && VISIBLE(item)) {
        func_040F08(player);
        func_136FD0(&offset, &player->view, &D_00258B00);
        angle = func_0013D8();
        near = func_0011F0();
        far = func_001200();
        func_001410(player->angle);
        if (!(player->flags & 0x80000000000UL))
            func_001210(0.05f, 10.0f);
        func_001228();
        func_083FB8();
        func_0AB208(1);
        func_0AB4B8(0);
        func_0AB498(0, 0xFFFFFFFF, 0xFFFFFFFF);
        func_0ACD60(1);
        if (player->flags & 0x80000000000UL) {
            func_0ACA08(1, 2);
        } else {
            D_0023F2A0 = 1;
            func_0ACA08(1, 1);
        }
        {
            float scale = 1.0f;

            func_0AB228(9);
            func_06F9C8(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_136FD0(&second_offset, &player->view, &D_00258B10);
                func_06F9C8(second, &second_offset, scale, mode);
            }
        }
        {
            float scale = 1.0f;

            func_0AB498(1, 0xFFFFFFFF, 0xFFFFFFFF);
            func_0ACA08(1, 2);
            func_0AB208(9);
            D_0023F2A0 = 7;
            func_06F9C8(item, &offset, scale, mode);
            if (second && VISIBLE(second)) {
                func_136FD0(&second_offset, &player->view, &D_00258B10);
                func_06F9C8(second, &second_offset, scale, mode);
            }
        }
        func_001410(angle);
        func_001210(near, far);
        func_001228();
        func_083FB8();
    }
}
