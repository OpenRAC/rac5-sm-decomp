/* RAC5 role
 * Symbol: func_1B4400
 * Name: InitShieldBubbleParticles
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Copies the shield template and both vectors into every allocated entry.
 *   Sets the duration to 6.25 and scales the starting alpha while leaving the end
 *   transparent.
 * Evidence: UpdateShieldBubble supplies the template. Both color words keep its RGB
 *   channels and only the first receives scaled alpha.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1B58C0
 */
struct Src1B3030 {
    int w_00;
    float v_04[3];
    float v_10[3];
    unsigned int c_1C;
};
struct Dst1B3030 {
    int w_00;
    float v_04[3];
    float v_10[3];
    int pad_1C;
    int z_20;
    float k_24;
    unsigned int c_28;
    unsigned int c_2C;
};

struct Dst1B3030 *func_097AF0(int *count, void *a, int b);

static __inline__ void vcopy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_1B4400(void *a0, struct Src1B3030 *src, float scale)
{
    int count;
    struct Dst1B3030 *tbl;
    struct Dst1B3030 *p;
    struct Dst1B3030 *end;
    unsigned int a;
    unsigned int w;

    tbl = func_097AF0(&count, a0, 1);
    if (count != 0) {
        p = tbl;
        end = p + count;
        for (; p != end; p++) {
            p->w_00 = src->w_00;
            vcopy(p->v_04, src->v_04);
            vcopy(p->v_10, src->v_10);
            p->z_20 = 0;
            p->k_24 = 6.25f;
            w = src->c_1C & 0x00FFFFFF;
            a = (src->c_1C >> 24) & 0xFF;
            p->c_28 = w | ((int)((float)a * scale) << 24);
            p->c_2C = src->c_1C & 0x00FFFFFF;
        }
    }
}
