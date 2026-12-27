/* RAC5 role
 * Symbol: func_0F7D88
 * Name: UpdateGiantClankScene
 * Kind: descriptive
 * Subsystem: Giant Clank / Scene update
 * Confidence: high
 * Behavior: Per-frame update of the giant Clank controller. It clears two
 *   flags, advances the opening fade while its counter is below about 12.5 frames
 *   (black, then a falling alpha, then white) and passes the matching level to
 *   func_0219D0. It then queues the frame callbacks for the object, runs the
 *   scene stages in order, copies the view position to D_002ECBB8 and passes
 *   func_13D0C8 an offset along the view direction whose length is the view
 *   distance times (1 + 4 * zoom), with the opposite sign. Nothing is
 *   returned.
 * Evidence: Slot update of the original class GCS. func_0656A8, func_0656F8
 *   and func_07E638 register the callbacks and func_0866F8 sets the overlay
 *   color. The purpose of several stage functions and the original field names
 *   are not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F8FB0
 */

/* LEVEL_15.REL:0x0F8FB0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 forward;
    char pad0C[0x30];
    Vec3 position;
} View;

typedef struct {
    char pad0[0x4403C];
    unsigned char dirty_4403C;
    char pad4403D[0xF];
    float timer_4404C;
    char pad44050[0x20];
    float zoom_44070;
} World;

extern World D_002A8B58;
extern unsigned char D_00144074;
extern Vec3 D_002ECBB8;
extern View D_002F3DB0;

extern void func_0F7D60(void);
extern void func_0F7D58(void);
extern void func_06C9B8(int a);
extern void func_0866F8(int index, unsigned int value, int first, int second);
extern void func_0219D0(float s);
extern void func_065748(void *o, void (*cb)(void));
extern int func_0656A8(void *o, void (*cb)(void), unsigned int key);
extern void func_07E638(int a, void (*fn)(void), void *g, int b);
extern int func_0656F8(void *o, void (*cb)(void *), unsigned int key);
extern void func_13D0C8(Vec3 *v);
extern void func_011BF0(float f);
extern void func_0F79D0(void);
extern void func_0F7A20(void);
extern void func_0F7A48(void);
extern void func_0F7A68(void *o);
extern void func_0F7A70(void *o);
extern void func_0F78D8(void);
extern void func_0F7980(void);
extern void func_13B120(void);
extern void func_132678(void);
extern void func_0F6590(void);
extern void func_132718(void);
extern void func_132758(void);
extern void func_0F63A8(void);
extern void func_0F76F8(void);
extern void func_0FA710(void);
extern void func_137368(void);
extern void func_125E88(void);
extern void func_127540(void);
extern void func_0F73D0(void);
extern void func_12B1F8(void);
extern void func_0F5360(void);

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Length3(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale3(Vec3 *d, Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

void func_0F7D88(void *o)
{
    Vec3 offset;
    float t;
    float a;
    float zoom;

    D_00144074 = 0;
    if (D_002A8B58.dirty_4403C != 0) {
        func_0F7D60();
        D_002A8B58.dirty_4403C = 0;
    }
    func_0F7D58();
    func_06C9B8(0);
    t = D_002A8B58.timer_4404C + 1.0f;
    if (t < (10.0f / STEP)) {
        func_0866F8(0, 0xFF000000, 0x26, 2);
        func_0219D0(0.0f);
        D_002A8B58.timer_4404C = t;
    } else if (t < (15.0f / STEP)) {
        a = 1.0f - (t - (10.0f / STEP)) * 0.23999998f;
        func_0866F8(0, (int)(a * 255.89999389648438f) << 24, 0x26, 2);
        func_0219D0(1.0f - a);
        D_002A8B58.timer_4404C = t;
    } else if (D_002A8B58.timer_4404C < (15.0f / STEP)) {
        func_0866F8(0, 0xFFFFFF, 0x26, 2);
        func_0219D0(1.0f);
        D_002A8B58.timer_4404C = t;
    }
    func_065748(o, func_0F79D0);
    func_0656A8(o, func_0F7A20, 0);
    func_07E638(7, func_0F7A48, o, 0);
    func_0656F8(o, (void (*)(void *))func_0F7A68, 0);
    func_0656F8(o, (void (*)(void *))func_0F7A70, 1);
    func_07E638(0x1D, func_0F78D8, 0, 0);
    func_0F7980();
    func_13B120();
    func_132678();
    func_0F6590();
    func_132718();
    func_132758();
    Copy3(&D_002ECBB8, &D_002F3DB0.position);
    zoom = D_002A8B58.zoom_44070 * 4.0f + 1.0f;
    Scale3(&offset, &D_002F3DB0.forward, zoom * -Length3(&D_002F3DB0.position));
    func_13D0C8(&offset);
    func_0F63A8();
    func_0F76F8();
    func_0FA710();
    func_137368();
    func_125E88();
    func_127540();
    func_0F73D0();
    func_12B1F8();
    func_011BF0(0.25f);
    func_0F5360();
}
