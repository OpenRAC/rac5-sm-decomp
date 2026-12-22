/* RAC5 role
 * Symbol: func_134EC8
 * Name: UpdateSharedStateTimers
 * Kind: descriptive
 * Subsystem: Giant Clank / Shared state
 * Confidence: medium
 * Behavior: Counts down two timers of the state block D_002F4F88 and sets
 *   its transition code to 1 while the first timer still runs. When both
 *   timers are over, the block is active and a request bit is set, it either
 *   uses one unit of the stock and restarts the timers and two ramp values,
 *   or, with an empty stock, plays sound 0x2E if the player is close enough.
 *   Without the request the transition code becomes 0 or -1 depending on two
 *   flag bits.
 * Evidence: The sound goes through func_12B2C0 with the settings of entry
 *   0x2E of D_002F2FE0 and D_0015D5C8, after a squared-distance test against
 *   the actor D_00177D78. The stock value is passed to func_0977D8, which
 *   stores a display value. What the stock counts is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x134EC8, LEVEL_21.REL + 0x134EC8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x134EC8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct State {
    char pad_00[0xC0];
    Vec3 pos;
    char pad_CC[0x54];
    int f120;
    int f124;
    char pad_128[0x10];
    float f138;
    char pad_13C[0x20];
    unsigned char f15C;
    char pad_15D[3];
    int state;
    char pad_164[0x88];
    float f1EC[2];
    float f1F4;
    float f1F8;
    int count;
} State;

typedef struct Actor {
    char pad_00[0x30];
    Vec3 pos;
} Actor;

typedef struct SoundCfg {
    char pad_00[0x10];
    float range;
} SoundCfg;

typedef struct SoundParams {
    char pad_00[8];
    float f08;
    float f0C;
    float f10;
    char pad_14[0x14];
    float f28;
} SoundParams;

extern State D_002F4F88;
extern Actor D_00177D78;
extern SoundCfg D_002F2FE0[];
extern SoundParams D_0015D5C8[];

extern void func_097740(void *value);
extern void func_097810(void *value);
extern void func_0977D8(void *value);
extern void *func_12B2C0(int a, void *b, void *c, void *d, float f0, float f1, float f2, float f3);

static __inline__ void PlayNear(int id, Vec3 *b)
{
    Actor *g = &D_00177D78;
    Vec3 *a = &g->pos;
    SoundCfg *cfg = &D_002F2FE0[id];
    float dx = g->pos.x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float d = dx * dx + dy * dy + dz * dz;

    if (!(cfg->range < d)) {
        SoundParams *pr = &D_0015D5C8[id];
        func_12B2C0(id, cfg, b, 0, pr->f0C, pr->f10, pr->f28, pr->f08);
    }
}

void func_134EC8(void)
{
    int i;
    int done;

    func_097740((void *)0x20);
    func_097810((void *)0x14);
    D_002F4F88.f1F8 -= 0.02666666731238365f;
    D_002F4F88.state = -1;
    if (D_002F4F88.f1F8 > 0.0f) {
        D_002F4F88.state = 1;
        return;
    }
    D_002F4F88.f1F4 -= 1.0f;
    if (D_002F4F88.f15C) {
        done = D_002F4F88.f138 <= 0.0f;
        if ((unsigned char)done) {
            if ((D_002F4F88.f124 & 0x8000) && D_002F4F88.f1F4 <= 0.0f) {
                if (D_002F4F88.count <= 0) {
                    PlayNear(0x2E, &D_002F4F88.pos);
                } else {
                    D_002F4F88.f1F8 = 1.0f;
                    D_002F4F88.state = 1;
                    D_002F4F88.f1F4 = 0.0f;
                    for (i = 0; i < 2; i++) {
                        D_002F4F88.f1EC[i] = (float)i * 0.5f;
                    }
                    D_002F4F88.count--;
                }
                func_0977D8((void *)D_002F4F88.count);
            } else if (D_002F4F88.f120 & 0x6000) {
                D_002F4F88.state = 0;
            } else {
                D_002F4F88.state = -1;
            }
        }
    }
}
