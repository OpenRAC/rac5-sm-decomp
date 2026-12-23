/* RAC5 role
 * Symbol: func_1427B8
 * Name: ArmorPickup_PlayerHook
 * Kind: descriptive
 * Subsystem: Pickups / ArmorPickup
 * Confidence: high
 * Behavior: Update hook of the player during the armor pick-up. While the
 *   animation time is between 0.47 and 1.23 seconds it takes the position of
 *   joint 56 and moves the armor along two axes of the player by the change
 *   since the last frame. It then calls the update function that was saved in
 *   the pickup.
 * Evidence: The accepted update of ArmorPickup puts this function in the
 *   hook table of the player. func_07C888 returns the animation time and
 *   func_07CDE8 the position of a joint. D_0021F84C holds the active pickup.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1427B8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1427B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Moby Moby;

typedef struct {
    char pad00[0x7C];
    float previousY;
    float previousX;
    void (*update)(Moby *moby);
} State;

struct Moby {
    char pad00[0x10];
    Vec3 forward;
    float pad1C;
    Vec3 side;
    float pad2C;
    Vec3 position;
    char pad3C[0x58 - 0x3C];
    State *data;
};

extern struct {
    Moby *moby;
} D_0021F84C;
extern float func_07C888(void *moby);
extern void func_07CDE8(void *object, float *dst, int jointIndex);

static __inline__ void addScaled(Vec3 *p, const Vec3 *axis, float scale)
{
    p->x += axis->x * scale;
    p->y += axis->y * scale;
    p->z += axis->z * scale;
}

void func_1427B8(Moby *moby)
{
    if (D_0021F84C.moby != 0) {
        State *data = D_0021F84C.moby->data;
        float phase = func_07C888(moby);

        if (phase > 0.46666667f && phase < 1.23333335f) {
            Vec3 p;
            float dy = 0.0f;
            float dx = 0.0f;

            func_07CDE8(moby, &p.x, 56);
            if (data->previousY == 0.0f) {
                data->previousY = p.y;
                data->previousX = p.x;
            } else {
                dy = p.y - data->previousY;
                data->previousY = p.y;
                dx = p.x - data->previousX;
                data->previousX = p.x;
            }
            addScaled(&D_0021F84C.moby->position, &moby->forward, dy);
            addScaled(&D_0021F84C.moby->position, &moby->side, dx);
        }
        data->update(moby);
    }
}
