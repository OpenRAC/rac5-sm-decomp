/* RAC5 role
 * Symbol: func_17F450
 * Name: UpdateIntMachineGlow
 * Kind: descriptive
 * Subsystem: Level object / Glow effect
 * Confidence: medium
 * Behavior: Runs only in states 1 and 2. In state 2 it gives the light a
 *   random alpha and uses the same alpha for the quad tint. It then grows the
 *   light radius to at most 0.2, fades the quad in to 1.0, advances its spin
 *   angle with wrap at pi, and draws an oriented quad from the cosine and sine
 *   of that angle.
 * Evidence: The class callback is IntMachine::update; func_108F30 and
 *   func_108F28 store the color and size of the light record and func_09D0E0
 *   is the oriented quad emitter. The meaning of the state values is inferred
 *   from this function only.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x17F450; one complete USA placement
 */

/* LEVEL_10.REL:0x17F450 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad0[0x5C];
    Vec3 *pos;
    char pad60[4];
    float size;
    float spin;
    float fade;
    unsigned int texture;
} Glow;

typedef struct {
    char pad0[0x45];
    unsigned char state;
    char pad46[0x58 - 0x46];
    Glow *glow;
} Machine;

extern unsigned int D_0022B6EC;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_108F30(Glow *g, unsigned int color);
extern void func_108F28(Glow *g, float size);
extern void func_09D0E0(Vec3 *pos, unsigned int texture, float width, float height, int color, float cosine, float sine, int mode);

static __inline__ void Draw(Vec3 *pos, unsigned int texture, int color, float size, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    func_09D0E0(pos, texture, size, size, color, c, s, 0);
}

void func_17F450(Machine *o)
{
    Glow *g = o->glow;
    unsigned int color = 0xFF40FF40;
    unsigned int alpha;

    switch (o->state) {
    case 0:
        return;
    case 2:
        alpha = (rand() % 255) << 24;
        func_108F30(g, (D_0022B6EC & 0xFFFFFF) | alpha);
        color = alpha | 0x40FF40;
    case 1:
        break;
    default:
        return;
    }
    g->size += 0.016666668f;
    if (g->size > 0.2f)
        g->size = 0.2f;
    func_108F28(g, g->size);
    g->fade += 0.016666668f;
    if (g->fade > 1.0f)
        g->fade = 1.0f;
    g->spin += 0.03490659f;
    if (g->spin > 3.1415927f)
        g->spin -= 6.2831855f;
    Draw(g->pos, g->texture, color, g->fade, g->spin);
}
