/* RAC5 role
 * Symbol: func_169690
 * Name: UpdateEnemyBodyEffects
 * Kind: descriptive
 * Subsystem: Enemies / Effects
 * Confidence: medium
 * Behavior: Per-frame step for the body of an enemy. When the enemy stands
 *   on a moving object it follows the change of that object's height since the
 *   last call. In state 0x18 it breaks into pieces with func_171728. When a
 *   request flag is set it draws a small textured light in the color of the
 *   control record at joints 12, 10 and 8 in the enabled view and clears the
 *   flag.
 * Evidence: The ground pointer at 0x54 and its last height at 0x58 are the
 *   fields that the accepted ground movement of the same enemy writes.
 *   func_083968 gives the position of a joint and func_0A0E90 draws a textured
 *   rectangle in the context returned by func_09F9F8. The name of the enemy is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x169690; one complete USA placement
 */

/* LEVEL_02.REL:0x169690 */
typedef struct {
    char pad_00[0x34];
    float y;
} Ground;

typedef struct {
    char pad_00[0xC];
    unsigned int color;
    char pad_10[0x4C];
    unsigned char draw_lights;
} Control;

typedef struct {
    char pad_00[0x54];
    Ground *ground;
    float ground_y;
} Body;

typedef struct {
    char pad_00[0x30];
    float x;
    float y;
    float z;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Control *control;
    Body *body;
} Enemy;

typedef struct RenderContext RenderContext;

extern unsigned int D_0020B434;
extern int D_0021C520;

extern void func_083968(void *object, float *position, int joint);
extern RenderContext *func_09F9F8(unsigned int slot, int alternate);
extern void func_0A0E90(RenderContext *context, const float *position, int texture, float width, float height, unsigned int color, int depth_offset);
extern void func_171728(Enemy *enemy, unsigned char owner);

static __inline__ void DrawSprite(const float *position, int texture, float width, float height, unsigned int color)
{
    unsigned int slot;

    for (slot = 0; slot < 1; slot++) {
        if (D_0020B434 & (1 << slot))
            func_0A0E90(func_09F9F8(slot, 0), position, texture, width, height, color, 0);
    }
}

static __inline__ void DrawLight(Enemy *enemy, Control *control, int joint)
{
    float position[4];

    func_083968(enemy, position, joint);
    DrawSprite(position, D_0021C520, 0.1f, 0.1f, control->color);
}

void func_169690(Enemy *enemy)
{
    Control *control = enemy->control;
    Body *body = enemy->body;

    if (body->ground != 0) {
        float y = body->ground->y;

        enemy->y += y - body->ground_y;
        body->ground_y = y;
    }
    if (enemy->state == 0x18)
        func_171728(enemy, 32);
    if (control->draw_lights) {
        DrawLight(enemy, control, 12);
        DrawLight(enemy, control, 10);
        DrawLight(enemy, control, 8);
        control->draw_lights = 0;
    }
}
