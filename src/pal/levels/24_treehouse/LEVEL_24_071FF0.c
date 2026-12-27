/* RAC5 role
 * Symbol: func_071FF0
 * Name: CreateLinkedEmitterEntry
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: medium
 * Behavior: Requests one entry using the linked emitter settings. Copies its vector and
 *   sets size 0.1, unit scale and a rate adjusted for 1/25 second.
 * Evidence: The same allocator serves CreateEmitterEntry. This variant reads the rate
 *   and period through an extra link.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x072148
 */
typedef struct {
    float x;
    float y;
    int i;
} Vec3;

typedef struct {
    char pad[0x0C];
    float a;
    float b;
} Param;

typedef struct {
    char pad[0x14];
    Param *param;
    char pad2[0x0C];
    Vec3 v;
} Holder;

typedef struct {
    char pad[0x14];
    Holder *holder;
} Root;

typedef struct {
    Vec3 v;
    float f0C;
    float f10;
    float f14;
    char f18;
} Res;

typedef struct {
    int flag;
} Local;

extern Res *func_0905B8(Local *l, Root *self, int n);

void func_071FF0(Root *self)
{
    Local local;
    Res *r;
    Holder *holder;
    Param *param;

    holder = self->holder;
    param = holder->param;
    local.flag = -1;
    r = func_0905B8(&local, self, 1);
    if (r != 0) {
        r->f14 = 0.1f;
        r->f0C = 1.0f;
        r->f10 = (param->a * (1.0f / 25.0f)) / param->b;
        r->f18 = 1;
        r->v = holder->v;
    }
}
