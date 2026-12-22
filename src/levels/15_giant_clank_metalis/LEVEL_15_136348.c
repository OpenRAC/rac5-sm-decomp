/* RAC5 role
 * Symbol: func_136348
 * Name: RestartTrackedTargetSound
 * Kind: descriptive
 * Subsystem: Audio / Positional sound
 * Confidence: high
 * Behavior: Stops the voice held by the tracked target D_002F4FBC, then
 *   starts a new positional sound at the target's position when the squared
 *   distance to the actor D_00177D78 does not exceed the configured range.
 *   When a voice exists afterwards, writes two of its float settings from
 *   D_0015D5F0 and D_0015D5D0 scaled by 0.2 and 0.5.
 * Evidence: func_12B488 stops the voice stored in a slot and func_12B2C0
 *   creates and plays a positional sound with values of table row 0 of
 *   D_0015D5C8. The meaning of the two voice floats at 0x14 and 0x18 is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x136348, LEVEL_21.REL + 0x136348; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x136348 */
typedef struct {
    float x, y, z;
} Vec3_t;

typedef struct {
    char pad0[0x14];
    float f14;
    float f18;
} Voice_t;

typedef struct {
    Voice_t *voice;
    char pad0[0x8C - 4];
    Vec3_t pos;
} Track_t;

typedef struct {
    char pad0[0x30];
    Vec3_t pos;
} Actor_t;

typedef struct {
    char pad0[0x10];
    float range;
} Cfg_t;

typedef struct {
    char pad0[8];
    float f08;
    float f0C;
    float f10;
    char pad1[0x28 - 0x14];
    float f28;
} Params_t;

extern Track_t D_002F4FBC;
extern Actor_t D_00177D78;
extern Cfg_t D_002F2FE0;
extern Params_t D_0015D5C8;
extern float D_0015D5F0;
extern float D_0015D5D0;

extern void func_12B488(void *slot, int id);
extern void *func_12B2C0(int idx, void *cfg, void *pos, void *out, float f0, float f1, float f2, float f3);

static __inline__ void Stop(Voice_t **slot)
{
    if (slot != 0) {
        if (*slot != 0) {
            func_12B488(slot, 0);
        }
    }
}

void func_136348(void)
{
    Vec3_t *b;
    Voice_t **slot;
    Actor_t *g;
    Vec3_t *a;
    Cfg_t *cfg;
    Voice_t *voice;
    float dx, dy, dz;
    float value;

    b = &D_002F4FBC.pos;
    slot = &D_002F4FBC.voice;
    Stop(slot);
    g = &D_00177D78;
    a = &g->pos;
    cfg = &D_002F2FE0;
    dx = g->pos.x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    value = dx * dx + dy * dy + dz * dz;
    if (!(cfg->range < value)) {
        value = D_0015D5C8.f28;
        func_12B2C0(0, cfg, b, slot, D_0015D5C8.f0C, D_0015D5C8.f10, value * 0.2f, D_0015D5C8.f08);
    }
    if (D_002F4FBC.voice != 0) {
        D_002F4FBC.voice->f14 = D_0015D5F0 * 0.2f;
    }
    voice = D_002F4FBC.voice;
    if (voice != 0) {
        voice->f18 = D_0015D5D0 * 0.5f;
    }
}
