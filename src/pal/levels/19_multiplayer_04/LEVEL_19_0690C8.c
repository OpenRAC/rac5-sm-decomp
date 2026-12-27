/* RAC5 role
 * Symbol: func_0690C8
 * Name: FillScaledVectorResult
 * Kind: descriptive
 * Subsystem: Object update
 * Confidence: medium
 * Behavior: Copies the holder vector and sets a scaled ratio when allocation
 *   succeeds.
 * Evidence: The result of func_0886B0 receives the ratio of two parameters
 *   and the vector. The flags are unidentified.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x069230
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

extern Res *func_0886B0(Local *l, Root *self, int n);

void func_0690C8(Root *self)
{
    Local local;
    Res *r;
    Holder *holder;
    Param *param;

    holder = self->holder;
    param = holder->param;
    local.flag = -1;
    r = func_0886B0(&local, self, 1);
    if (r != 0) {
        r->f14 = 0.1f;
        r->f0C = 1.0f;
        r->f10 = (param->a * (1.0f / 25.0f)) / param->b;
        r->f18 = 1;
        r->v = holder->v;
    }
}
