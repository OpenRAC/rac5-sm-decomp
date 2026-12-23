/* RAC5 role
 * Symbol: func_17B9E8
 * Name: DartShooterController::update
 * Kind: recovered
 * Subsystem: Ryllus / Dart shooter
 * Confidence: high
 * Behavior: Per-frame update of the controller that raises the dart shooter.
 *   In state 0 it waits until the player is inside the trigger volume; when
 *   the scene was not seen yet it starts state 1 with its own camera,
 *   otherwise it goes to state 2. In state 1 the clock runs, the object sinks
 *   from 98 to 91 with a smooth step once the clock has passed 0.2, and at 1.2
 *   the normal camera returns, the scene is marked as seen and state 2 starts.
 *   The shooters are updated in states 1 and 2.
 * Evidence: The class table of the module names this function as the update
 *   callback of DartShooterController. func_08B060 tests the player position
 *   against the volume, func_027BF0 and func_027C68 read and set the seen
 *   flag, func_001088 installs a camera callback and func_17BC70 selects the
 *   next shooter. The clock advances by 0.01 per frame. What func_08E718
 *   selects is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x17B9E8; one complete USA placement
 */

/* LEVEL_02.REL:0x17B9E8 */
typedef struct Cfg {
    char pad_00[0x14];
    int w14;
    float timer;
} Cfg;

typedef struct Obj {
    char pad_00[0x30];
    float height;
    char pad_34[0x11];
    unsigned char b45;
    char pad_46[0xE];
    Cfg *cfg;
} Obj;

extern int func_027BF0(int offset, unsigned char mask);
extern void func_027C68(int a, int b, int c);
extern int func_01ACB0(void);
struct TriggerVolume;
extern int func_08B060(const struct TriggerVolume *volume, const float *point);
extern void func_08E718(int a);
extern void func_001088(int a, void *cb, Obj *o);
extern void *func_001370(float *horizontal, float *vertical, int slot, Obj *o);
extern void *func_003008(float *horizontal, float *vertical, int slot, int player);
extern void func_17BC70(Obj *o);

static __inline__ void WaitState(Obj *o, Cfg *cfg)
{
    int w;

    w = cfg->w14;
    func_027BF0(0x19, 0xFF);
    if (w == 0) {
        return;
    }
    if (func_08B060((const struct TriggerVolume *)w, (const float *)(func_01ACB0())) == 0) {
        return;
    }
    if (func_027BF0(0x19, 0xFF) != 1) {
        cfg->timer = 0.0f;
        o->b45 = 1;
        func_08E718(0);
        func_001088(0, func_001370, o);
    } else {
        o->b45 = 2;
    }
}

static __inline__ float SmoothStep(float t)
{
    float t2;

    if (t <= 0.0001f) {
        return 98.0f;
    }
    if (t >= 0.999f) {
        return 91.0f;
    }
    t2 = t * t;
    return (t2 * -2.0f * t + t2 * 3.0f) * -7.0f + 98.0f;
}

void func_17B9E8(Obj *o)
{
    Cfg *cfg;

    cfg = o->cfg;
    if (o->b45 == 0) {
        WaitState(o, cfg);
        return;
    }
    if (o->b45 == 1) {
        func_17BC70(o);
        cfg->timer = cfg->timer + 0.0099998005f;
        if (cfg->timer > 1.2f) {
            func_001088(0, func_003008, 0);
            func_08E718(2);
            o->b45 = 2;
            o->height = 98.0f;
            func_027C68(0x19, 1, 0xFF);
            return;
        }
        func_001088(0, func_001370, o);
        if (cfg->timer > 0.2f) {
            o->height = SmoothStep(cfg->timer - 0.2f);
        } else {
            o->height = 98.0f;
        }
        return;
    }
    func_17BC70(o);
}
