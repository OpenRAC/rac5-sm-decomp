/* RAC5 role
 * Symbol: func_1A2758
 * Name: PlacePointBesideHero
 * Kind: inferred
 * Subsystem: Actors / Target placement
 * Confidence: medium
 * Behavior: Writes a point five units to the side of the shared position
 *   that func_01A0E0 returns, at height 16.2. The side direction is the cross
 *   product of D_00230D88 and the normalised horizontal direction from the
 *   object to that position. A flag byte of the object's linked record chooses
 *   the left or the right side.
 * Evidence: func_01A0E0 returns the address of one shared record that holds
 *   a position, taken here to be the position of the hero, and it is read for
 *   both the direction and the base point. The normalisation is skipped when
 *   the squared distance is close to zero.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A2758; one complete USA placement
 */

/* LEVEL_03.REL:0x1A2758 */
struct Link1A2758 {
    char pad_00[0xB3];
    unsigned char b_B3;
};
struct Obj1A2758 {
    char pad_00[0x30];
    float x_30;
    char pad_34[0x04];
    float z_38;
    char pad_3C[0x18];
    struct Link1A2758 *p_54;
};

extern float D_00230D88[3];

extern float sqrtf(float x);

float *func_01A0E0(void);

static __inline__ void vcross(float *r, float *a, float *b)
{
    r[0] = a[1] * b[2] - a[2] * b[1];
    r[1] = a[2] * b[0] - a[0] * b[2];
    r[2] = a[0] * b[1] - a[1] * b[0];
}

void func_1A2758(struct Obj1A2758 *o, float *out)
{
    struct Link1A2758 *s;
    float *tgt;
    float *base;
    float d[3];
    float c[3];
    float one;
    float len;
    float scale;
    float k;

    s = o->p_54;
    tgt = func_01A0E0();
    d[0] = tgt[0] - o->x_30;
    d[2] = tgt[2] - o->z_38;
    scale = d[0] * d[0] + d[2] * d[2];
    if (!(scale < 2.384185791015625e-07f)) {
        one = 1.0f;
        len = sqrtf(scale);
        scale = one / len;
        d[0] = scale * d[0];
        d[2] = scale * d[2];
    }
    d[1] = 0.0f;
    vcross(c, D_00230D88, d);
    base = func_01A0E0();
    k = -5.0f;
    if (s->b_B3) {
        k = 5.0f;
    }
    out[0] = base[0] + c[0] * k;
    out[2] = base[2] + c[2] * k;
    out[1] = 16.200000762939453f;
}
