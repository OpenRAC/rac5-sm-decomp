/* RAC5 role
 * Symbol: func_08D330
 * Name: DrawRotatedScaledQuad
 * Kind: descriptive
 * Subsystem: Renderer / 2D quad
 * Confidence: medium
 * Behavior: Builds a four-corner quad from two x and two y coordinates and a
 *   left and right x offset, gives each corner its own color, then scales the
 *   corners by the two factors and rotates them by the angle with 11-bit
 *   fixed-point factors. The corners are written as float vertices with z 0 to
 *   the scratchpad and handed to func_085428. State bit 2 is switched on first
 *   when it is not already active.
 * Evidence: func_081290 with 9 follows the test of bit 2 in D_00150A68 and
 *   D_00150A6C and sets that bit, like the other 2D drawing functions. The
 *   factors come from cosf and sinf of the third float and from the first two
 *   floats, where 1.0 is the special value 0x800. What the constant 0xFFFFFF
 *   selects in func_085428 is assumed to be a color mask.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x08D330, LEVEL_21.REL + 0x08D330; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x08D330 */
extern float cosf(float x);
extern float sinf(float x);
extern void *memset(void *p, int c, unsigned int n);
extern void func_089CC8(void);
extern void func_081290(int a);
extern void func_085428(int n, int dst, int mask);

extern unsigned int D_00150A68;
extern unsigned int D_00150A6C;

typedef struct {
    short x;
    short y;
    short z;
} V3s;

typedef struct {
    unsigned int c;
    float x;
    float y;
    float pad;
} Out;

static inline int Fix(float x)
{
    if (x == 1.0f)
        return 0x800;
    if (x == 0.0f)
        return 0;
    return (int)((x - (float)(int)x) * 2047.0f) | ((int)x << 11);
}

static inline int Scale(int v, int s)
{
    if (s == 0x800)
        return v;
    return (v * s) >> 11;
}

void func_08D330(float sx, float sy, float ang, short x0, short y0, short x1, short y1, short dx0, short dx1, int c0, int c1, int c2, int c3)
{
    int fx;
    int fy;
    int fc;
    int fs;
    V3s v[4];
    Out *o;
    int i;
    int x;
    int y;

    func_089CC8();
    if ((D_00150A68 & 4) == 0 || (D_00150A6C & 4) != 0) {
        func_081290(9);
        D_00150A6C = D_00150A6C & ~4;
        D_00150A68 = D_00150A68 | 4;
    }
    fx = Fix(sx);
    fy = Fix(sy);
    fc = Fix(cosf(ang));
    fs = Fix(sinf(ang));
    memset(&v[0], 0, 6);
    v[0].x = x0 + dx0;
    v[0].y = y0;
    memset(&v[1], 0, 6);
    v[1].x = x1 + dx0;
    v[1].y = y0;
    memset(&v[2], 0, 6);
    v[2].x = x0 + dx1;
    v[2].y = y1;
    memset(&v[3], 0, 6);
    v[3].x = x1 + dx1;
    v[3].y = y1;
    {
        unsigned int col[4] = { c0, c1, c2, c3 };
        o = (Out *)0x70000000;
        for (i = 0; i < 4; i++) {
            V3s t;
            o->c = col[i];
            t = v[i];
            t.x = Scale(t.x, fx);
            t.y = Scale(t.y, fy);
            x = Scale(t.x, fc) - Scale(t.y, fs);
            y = Scale(t.y, fc) + Scale(t.x, fs);
            t.x = x;
            t.y = y;
            o->x = (float)t.x + 0.0f;
            o->y = (float)t.y + 0.0f;
            o->pad = 0;
            o++;
        }
    }
    func_085428(4, 0x70000000, 0xFFFFFF);
}
