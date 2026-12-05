/* USA LEVEL_01.REL:0x042078, hero per-frame state update, 21,792 bytes (5 December 2026).
 * One switch on the state at hero offset 0x100 with 79 cases and a jump table.
 * Measured with the gnu-ee-trial-divpad compiler and the r5900-mfc1 assembler:
 * 21,808 bytes linked; 61 of the 66 jump-table regions (prologue included) are
 * exact and 5,269 of 5,448 region words match.
 * Case 35: the 64-bit mask ~(1 << 37) expands to seven instructions with the
 * pinned GNU assembler and to four in retail. Case 58: one branch target lands
 * on the other side of a hazard nop. Case 59: one extra loop-alignment nop that
 * follows the case 35 size, plus saved-register choices. Cases 75 and 78: the
 * table loads at D_0020E3E0 are scheduled ahead of the hero stores.
 * The other 14 USA placements were not measured. Retry once an assembler that
 * expands the case 35 mask like retail is qualified. No matching credit.
 */
#define F32(p, o) (*(float *)((char *)(p) + (o)))
#define S32(p, o) (*(int *)((char *)(p) + (o)))
#define U32(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define S16(p, o) (*(short *)((char *)(p) + (o)))
#define U16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define S8(p, o) (*(signed char *)((char *)(p) + (o)))
#define U8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define U64(p, o) (*(unsigned long long *)((char *)(p) + (o)))
#define PTR(p, o) (*(char **)((char *)(p) + (o)))

extern void *memset(void *p, int c, unsigned int n);
extern void *memcpy(void *d, const void *s, unsigned int n);
extern float sqrtf(float x);
extern float tanf(float x);
extern float acosf(float x);
extern int rand(void);
extern void func_001088(int a, int b, int c);
extern void func_0036E8(int a, int b, float x, float y);
extern void func_003888(void *a, void *b, float x, float y);
extern void func_0038B8(float *v, int n, float f, int k);
extern void func_003970(int a, int b, float f);
extern void func_0039F0(int a, int b, float f);
extern void func_0135B8(char *a, int b, int c);
extern int func_013FE0(char *a, float *b, int c, int d, float x, float y);
extern int func_014810(int a, int b);
extern void func_01A800(int a);
extern void func_01A828(int a, int b);
extern float func_01F918(int a, int b, int c, int d, int e, int f, float x);
extern int func_020CE0(int a, int b, int c, int d, int e, int f, int g, float x);
extern int func_023CC8(char *p);
extern int func_024628(int a, int b);
extern int func_0250E8(int a, int b);
extern void func_03C4F8(char *p);
extern void func_03F198(char *h);
extern void func_0412D0(char *h, int a);
extern void func_041988(char *h, int a);
extern void func_041EC0(char *h);
extern void func_047598(char *h, int a);
extern void func_0477E0(char *h, int a, int b);
extern void func_047D60(char *h);
extern void func_047FC8(char *h);
extern void func_0486A0(char *h);
extern void func_048948(char *h);
extern void func_048EE8(char *h, int a, float x);
extern void func_048F48(char *h);
extern void func_048F68(char *h);
extern void func_0494C8(char *h, int a, int b, float x, float y, float z);
extern int func_049B88(float x, float *a, float *b);
extern int func_049C28(char *h, float *a, float *b, float *c, char *d, float x, float y);
extern int func_04A150(char *h, int a, int b, float x, float y);
extern void func_04A490(char *h, float f);
extern void func_04A4C0(char *h);
extern int func_04A530(char *h);
extern int func_04A620(char *h);
extern int func_04A6C0(char *h);
extern int func_04A998(char *h);
extern void func_04AA58(char *h);
extern void func_04AB20(char *h);
extern void func_04ABE8(char *h);
extern int func_04AC48(char *h);
extern int func_04AD00(char *h);
extern int func_04B390(char *h);
extern void func_04BD18(char *h);
extern void func_04C1D0(char *h);
extern void func_04D6D8(char *h);
extern void func_04D7D8(char *h);
extern int func_04DA70(char *h, int a, int b, int c, float x, float y);
extern void func_04DAA0(char *h, int a, float x);
extern void func_04DB68(char *h);
extern void func_04DBB8(char *h);
extern void func_04E358(char *h);
extern void func_04E7A8(char *h);
extern void func_04FE40(char *h);
extern void func_050F00(char *h);
extern void func_0518D0(char *h);
extern void func_053630(char *h);
extern void func_054430(char *h);
extern void func_057E20(char *h);
extern void func_05D9F8(char *h);
extern void func_063628(char *h);
extern void func_064FF8(char *h);
extern void func_0661A8(char *h);
extern void func_06A798(char *h, int a);
extern int func_06AA08(char *h);
extern void func_06AA40(char *h, int a);
extern int func_06AE60(char *h);
extern void func_06AE78(char *h, float *a, float *b);
extern void func_078DB8(int a, int b, int c);
extern float func_07CA60(int a);
extern float func_07CA90(int a);
extern int func_07CAB8(char *p, int a);
extern void func_07CB58(char *p, int a, float t);
extern void func_07CD28(char *p, int a, int b, int c, float x, float y);
extern int func_07CE40(char *p);
extern void func_0809D0(char *p, char *d, int a2, int a3, int a4, int a5, int a6, int a7, float x, float y, float z, float w);
extern void func_087DE8(unsigned int a);
extern int func_088BA8(char *p);
extern void func_0A6000(int a, unsigned int b, int c, int d, int e, int f);
extern int func_0A6038(int a);
extern int func_0BC280(void);
extern void func_0CA018(int a);
extern void func_124208(float *d, float *s, float *p, float f);
extern void func_131468(void *p);
extern int func_17CB10(char *p);
extern int func_1AE608(int a, int b, int c);
extern int func_1C7618(char *p);

extern float D_001EF29C;
static __inline__ int c00_Min(const int *a, const int *b)
{
    return *(*a < *b ? a : b);
}
static __inline__ float c00_Rand(float lo, float rg) { return (float)rand() * 4.656612873077393e-10f * rg + lo; }

extern char *D_001F3FAC;

typedef struct { float a, b, c, d; } c01_V;
static __inline__ void c01_Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

extern float D_001F4750;
extern char D_001F46C8[];

extern char D_001F4690[];
extern char D_001F4638[];

extern float D_00217E78;
static __inline__ void c03_Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ int c54_Min(const int *a, const int *b)
{
    return *(*a < *b ? a : b);
}
static __inline__ int c54_Count(void)
{
    int two = 2;
    int t = (int)(D_001EF29C * 59.99880218505859375f);
    return c54_Min(&t, &two);
}
static __inline__ void c54_Spring(char *h, int n, float base, float k, float j, float bound)
{
    float *pos = &F32(h, 0x23C);
    float *vel = &F32(h, 0x244);
    float d;
    if (n > 0) {
        do {
            d = (base - *pos) * k - *vel * j;
            *vel = d;
            if (d > bound)
                *vel = bound;
            else if (d < -bound)
                *vel = -bound;
            *pos = *pos + *vel;
        } while (--n);
    }
}

static __inline__ void c04_Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
static __inline__ int c04_Min2(const int *a, const int *b) { return *(*a < *b ? a : b); }

static __inline__ int c05_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }

static __inline__ void c58_Blend(float *d, float *a, float *b, int i, float t)
{
    float t2, v;
    if (t <= 1e-4f) {
        v = b[i];
    } else if (t >= 0.999f) {
        v = a[i];
    } else {
        t2 = t * t;
        v = (a[i] - b[i]) * ((t2 * -2.0f) * t + t2 * 3.0f) + b[i];
    }
    d[i] = v;
}
static __inline__ float *c58_Blend3(char *h, float t)
{
    float *d = &F32(h, 0x30);
    float *pb = &F32(h, 0x194);
    float *pa = &F32(h, 0x184);
    c58_Blend(d, pa, pb, 0, t);
    c58_Blend(d, pa, pb, 1, t);
    c58_Blend(d, pa, pb, 2, t);
    return d;
}
static __inline__ int c58_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }
static __inline__ void c58_Spring(char *h, int t, float c)
{
    float *x = &F32(h, 0x23C);
    float *v = &F32(h, 0x244);
    int two = 2;
    int k;
    float kk, dd, mm, acc;
    k = c58_Min(&t, &two);
    kk = F32(h, 0x248);
    dd = F32(h, 0x24C);
    mm = F32(h, 0x250);
    if (k > 0) do {
        acc = (c - *x) * kk - *v * dd;
        *v = acc;
        if (mm < acc) *v = mm;
        else if (acc < -mm) *v = -mm;
        *x = *x + *v;
        k--;
    } while (k != 0);
}

static __inline__ int c16_Min(const int *a, const int *b)
{
    return *(*a < *b ? a : b);
}

static __inline__ int c17_Min(const int *a, const int *b)
{
    return *(*a < *b ? a : b);
}

static __inline__ int c18_Min(const int *a, const int *b)
{
    return *(*a < *b ? a : b);
}

static __inline__ int c19_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }

extern float D_001F45EC;
static __inline__ int c14_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }

static __inline__ int c07_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }

static __inline__ int c11_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }

static __inline__ int c20_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }

static __inline__ int c21_Min(const int *a, const int *b) { return *(*a < *b ? a : b); }

extern char *D_001F4614;

extern char *D_001F4728;
static __inline__ void c41_Copy3b(float *d, float *s)
{
    *d++ = *s++;
    *d++ = *s++;
    *d = *s;
}
static __inline__ void c41_Copy3c(float *d, float *s)
{
    d[0] = *s++;
    d[1] = *s++;
    d[2] = *s;
}
static __inline__ void c41_Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

extern char D_00003008[];

static __inline__ float *c59_Clamp(float *v, float *lo, float *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}
extern float D_001F4744;
extern float D_001F4748;
extern float D_001F474C;
extern float D_00217E88[3];
static __inline__ int c59_Min(const int *a, const int *b)
{
    return *(*a < *b ? a : b);
}
static __inline__ void c59_Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void c63_Norm(char *h, float *d)
{
    float *n = (float *)(h + 0x20);
    float len2, len, inv;
    len2 = F32(h, 0x210) * F32(h, 0x210) + d[1] * d[1] + d[2] * d[2];
    if (len2 < 2.3841858e-07f)
    {
        F32(h, 0x210) = F32(h, 0x20);
        d[1] = n[1];
        d[2] = n[2];
    }
    else
    {
        len = sqrtf(len2);
        inv = 1.0f / len;
        F32(h, 0x210) = inv * F32(h, 0x210);
        d[1] = inv * d[1];
        d[2] = inv * d[2];
    }
}

extern int D_00234FF4;
extern float D_00234FF0;
extern float D_001F4758;
extern float D_001F475C;
extern float D_001F4760;
extern float D_001F4764;
extern float D_001F4768;
extern float D_001F476C;
extern float D_001F4770;
extern float D_001F4774;
extern float D_001F4778;
extern float D_001F477C;

extern float D_0020E3E0[];
extern char D_0020F6C8[];
static __inline__ void c75_Madd(float *d, const float *a, const float *b, float k)
{
    d[0] = a[0] + b[0] * k;
    d[1] = a[1] + b[1] * k;
    d[2] = a[2] + b[2] * k;
}

static __inline__ void c76_Lerp(float *d, const float *a, const float *b, float u, float t)
{
    d[0] = a[0] * u + b[0] * t;
    d[1] = a[1] * u + b[1] * t;
    d[2] = a[2] * u + b[2] * t;
}
static __inline__ void c76_Madd(float *d, const float *a, const float *b, float k)
{
    d[0] = a[0] + b[0] * k;
    d[1] = a[1] + b[1] * k;
    d[2] = a[2] + b[2] * k;
}

static __inline__ void c77_Copy3(float *d, const float *a)
{
    d[0] = a[0];
    d[1] = a[1];
    d[2] = a[2];
}
static __inline__ void c77_Add(float *d, const float *a, const float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}
static __inline__ void c77_Madd(float *d, const float *a, const float *b, float k)
{
    d[0] = a[0] + b[0] * k;
    d[1] = a[1] + b[1] * k;
    d[2] = a[2] + b[2] * k;
}
static __inline__ void c77_Lerp(float *d, const float *a, const float *b, float u, float t)
{
    d[0] = a[0] * u + b[0] * t;
    d[1] = a[1] * u + b[1] * t;
    d[2] = a[2] * u + b[2] * t;
}

static __inline__ void c78_Madd(float *d, const float *a, const float *b, float k)
{
    d[0] = a[0] + b[0] * k;
    d[1] = a[1] + b[1] * k;
    d[2] = a[2] + b[2] * k;
}

void func_042078(char *h)
{
    char buf[16];
    char *m = h + 0xC0;

    func_03BE20(h);
    switch (S16(h, 0x100)) {
    case 0:
        {
            float s;
            float z;
            float f1;
            float f2;
            float f3;
            float f4;
            float lim;
            float *px;
            float *pv;
            float d;
            float amt;
            float len2;
            float len;
            float inv;
            float *src;
            char *e;
            float *dst;
            int two;
            int t;
            int n;
            int moving;
            int cur;

            memset(buf, 0, 16);
            s = F32(m, 0x10);
            if (U32(h, 0xD4) & 0x300)
                U64(h, 0x960) &= ~(1ULL << 52);
            func_0477E0(h, 1, 0);
            func_04E358(h);
            t = (int)(D_001EF29C * 59.99880218505859375f);
            two = 2;
            n = c00_Min(&t, &two);
            f1 = F32(h, 0x2E0);
            f2 = F32(h, 0x2E8);
            f3 = F32(h, 0x2EC);
            lim = F32(h, 0x2F0);
            px = (float *)(h + 0x2DC);
            pv = (float *)(h + 0x2E4);
            if (n > 0)
            do
            {
                d = (f1 - *px) * f2 - *pv * f3;
                *pv = d;
                if (d > lim)
                    *pv = lim;
                else if (d < -lim)
                    *pv = -lim;
                *px = *px + *pv;
                n--;
            } while (n != 0);
            F32(h, 0x34) = F32(h, 0x2DC);
            z = 0.0f;
            if (z < s)
            {
                if (((U32(h, 0xD4) & 0x40) != 0 || F32(h, 0xE0) < z) && S32(h, 0x9A0) != 1)
                {
                    F32(h, 0x2C0) = z;
                    S16(h, 0x102) = 0x34;
                }
                else
                    S16(h, 0x102) = 2;
            }
            amt = 0.125f;
            moving = 0;
            if (F32(h, 0xA90) <= 0.0f)
            {
                F32(h, 0xA90) = c00_Rand(10.000200271606445f, 14.00027847290039f);
                S32(h, 0x36C) = S32(h, 0xA94);
                if (S32(h, 0xA94) == 0x4A)
                    S32(h, 0xA94) = 0x4B;
                else
                    S32(h, 0xA94) = 0x4A;
                func_04DA70(h, S32(h, 0x36C), 0, 1, 0.20000000298023224f, 0.0f);
            }
            else
            {
                cur = S32(h, 0x36C);
                if ((unsigned)(cur - 0x4A) < 2)
                {
                    if (func_07CAB8(PTR(h, 0x59C), 0))
                    {
                        amt = 0.5f;
                        moving = 1;
                    }
                }
                else
                    moving = cur != 0;
            }
            if (moving)
                func_04DA70(h, 0, 0, 1, amt, 0.0f);
            if ((int)(U64(h, 0x960) >> 52) & 1)
            {
                src = (float *)(h + 0xA0);
                dst = (float *)(h + 0x210);
                e = h + 0x200;
                F32(h, 0x210) = F32(h, 0xA0);
                dst[1] = src[1];
                dst[2] = src[2];
                S32(dst, 0xC) = 0;
                S32(e, 0x14) = 0;
                len2 = F32(h, 0x210) * F32(h, 0x210) + dst[1] * dst[1] + dst[2] * dst[2];
                if (!(len2 < 2.384185791015625e-7f))
                {
                    len = sqrtf(len2);
                    inv = 1.0f / len;
                    F32(h, 0x210) = F32(h, 0x210) * inv;
                    dst[1] = dst[1] * inv;
                    dst[2] = dst[2] * inv;
                }
                S32(e, 0x1C) = 0;
                F32(h, 0x26C) = 1.0f;
                func_048948(h);
            }
            func_041988(h, 0);
        }
        break;
    case 23: {
        char buf[16];
        float z;
        char *e = h + 0x200;
        func_0135B8(buf, e, 0);
        func_047FC8(h);
        func_0477E0(h, 0, 0);
        z = 0.0f;
        if (z < F32(m, 0x10)) {
            if (((U32(h, 0xD4) & 0x40) != 0 || F32(h, 0xE0) < z) && S32(h, 0x9A0) != 1) {
                F32(h, 0x2C0) = z;
                S16(h, 0x102) = 0x34;
                func_0135B8(e, buf, 0);
            } else {
                S16(h, 0x102) = 2;
            }
        }
        if (func_07CAB8(PTR(h, 0x59C), 1)) {
            S16(h, 0x102) = 0;
            func_04DA70(h, 0, 0, 1, 0.2f, 0.0f);
        }
        func_041988(h, 1);
        break;
    }
    case 56: case 62: {
        float z;
        char *e = h + 0x200;
        int fl;
        func_0135B8(buf, e, 0);
        func_047FC8(h);
        func_0477E0(h, 0, 0);
        z = 0.0f;
        if (z < F32(m, 0x10)) {
            if (((U32(h, 0xD4) & 0x40) != 0 || F32(h, 0xE0) < z) && S32(h, 0x9A0) != 1) {
                F32(h, 0x2C0) = z;
                S16(h, 0x102) = 0x34;
                func_0135B8(e, buf, 0);
            } else {
                S16(h, 0x102) = 2;
                func_0135B8(e, buf, 0);
            }
        }
        if (S16(h, 0x100) == 0x3E) {
            func_024628(10, S32(h, 0xF8));
            if (PTR(h, 0x5A4) == 0)
                break;
            fl = S32(h, 0xD4);
            if (S32(D_001F3FAC, 0x24) == 2 ? (fl & 0x2200) : (fl & 0x2000)) {
                if (func_023CC8(h) && S32(h, 0x9A0) == 0xA)
                    break;
            }
            S16(h, 0x102) = 0;
            func_04DA70(h, 0, 0, 1, 0.2f, 0.0f);
        } else {
            if (func_07CAB8(PTR(h, 0x59C), 0)) {
                S16(h, 0x102) = 0;
                func_04DA70(h, 0, 0, 1, 0.2f, 0.0f);
            }
        }
        break;
    }
    case 30: {
        float z;
        char *e = h + 0x200;
        func_0135B8(buf, e, 0);
        func_047FC8(h);
        func_0477E0(h, 0, 0);
        z = 0.0f;
        if (z < F32(m, 0x10)) {
            if (((U32(h, 0xD4) & 0x40) != 0 || F32(h, 0xE0) < z) && S32(h, 0x9A0) != 1) {
                F32(h, 0x2C0) = z;
                S16(h, 0x102) = 0x34;
                func_0135B8(e, buf, 0);
            } else {
                S16(h, 0x102) = 2;
            }
        }
        if (func_07CAB8(PTR(h, 0x59C), 0)) {
            S16(h, 0x102) = 0;
            func_04DA70(h, 0, 0, 1, 0.2f, 0.0f);
        }
        func_041988(h, 1);
        break;
    }
    case 69: {
        float z;
        char *e = h + 0x200;
        func_0135B8(buf, e, 0);
        func_047FC8(h);
        func_0477E0(h, 0, 0);
        z = 0.0f;
        if (z < F32(m, 0x10)) {
            if (((U32(h, 0xD4) & 0x40) != 0 || F32(h, 0xE0) < z) && S32(h, 0x9A0) != 1) {
                F32(h, 0x2C0) = z;
                S16(h, 0x102) = 0x34;
                func_0135B8(e, buf, 0);
            } else {
                S16(h, 0x102) = 2;
            }
        }
        if (func_07CAB8(PTR(h, 0x59C), 0)) {
            S16(h, 0x102) = 0;
            func_04DA70(h, 0x59, 0, 1, 0.2f, 0.0f);
        }
        func_041988(h, 1);
        break;
    }
    case 72:
        if ((int)(U64(h, 0x960) >> 52) & 1)
            func_048948(h);
        if (U8(PTR(h, 0x5A4), 0x45) != 11)
            S16(h, 0x102) = 0;
        func_041988(h, 1);
        break;
    case 1:
    {
        float k = 0.3f;
        float x0;
        int x;
        float f;
        int sel;
        int b;
        F32(h, 0x230) = k;
        F32(h, 0x234) = 0.2f;
        F32(h, 0x238) = 0.05f;
        if ((unsigned)(S32(h, 0x36C) - 0x10) < 2) {
            float t = func_07CA90((int)PTR(h, 0x59C));
            if (t < 0.16666667f)
                S32(h, 0x230) = 0;
            else if (k < t)
                S32(h, 0x230) = 0;
        }
        x0 = F32(m, 0x10);
        *(c01_V *)buf = *(c01_V *)m;
        F32(h, 0x26C) = x0;
        if (x0 == 0.0f)
            S32(h, 0x26C) = 0;
        else {
            f = F32(m, 0x1C);
            if (0.5f < __builtin_fabsf(f) || (S32(m, 0x14) & 0xA0)) {
                c01_Copy4((float *)(h + 0x210), (float *)buf);
                F32(h, 0x26C) = 1.0f;
            } else
                S32(h, 0x26C) = 0;
        }
        S32(h, 0x240) = 0;
        func_0486A0(h);
        func_047D60(h);
        func_048F48(h);
        x = S32(m, 0x14);
        sel = S32(D_001F3FAC, 0x24);
        b = (sel == 2 ? x & 0x800 : x & 0x200);
        if (b != (sel == 2 ? 0x800 : 0x200))
            S16(h, 0x102) = 0;
        func_041988(h, 0);
        if (F32(h, 0x274) > 0.0f) {
            if (S32(h, 0x36C) != 0x11)
                func_04DA70(h, 0x11, 0, 1, 0.125f, 0.0f);
        } else if (F32(h, 0x274) < 0.0f) {
            if (S32(h, 0x36C) != 0x10)
                func_04DA70(h, 0x10, 0, 1, 0.125f, 0.0f);
        } else {
            if (S32(h, 0x36C) != 0xF)
                func_04DA70(h, 0xF, 0, 1, 0.125f, 0.0f);
        }
    }
        break;
    case 52:
    {
        float sv[3];
        float o[4];
        char *a = h + 0x200;
        char *b = h + 0x1C4;
        int pi = (int)(h + 0x30);
        float *v;
        float *s;
        float l;
        float inv;
        char *d;
        int r;
        func_041988(h, 1);
        func_0135B8(buf, (int)a, 0);
        func_0135B8(a, (int)b, 0);
        func_047FC8(h);
        func_0477E0(h, 0, 1);
        sv[0] = F32(pi, 0);
        sv[1] = F32(pi, 4);
        sv[2] = F32(pi, 8);
        func_048F48(h);
        if (func_049B88(0.7f, o, (float *)pi)) {
            F32(pi, 0) = sv[0];
            F32(pi, 4) = sv[1];
            F32(pi, 8) = sv[2];
            if (F32(h, 0x270) < D_001F4750)
                F32(h, 0x270) = D_001F4750;
        }
        func_0135B8(b, (int)a, 0);
        func_0135B8(a, (int)buf, 0);
        if (F32(h, 0x240) == 0.0f) {
            S16(h, 0x102) = 0;
            func_04DA70(h, 0, 0, 1, 0.125f, 0.0f);
            break;
        }
        if (!((U64(h, 0x960) >> 52) & 1))
            S16(h, 0x102) = 2;
        d = D_001F46C8;
        r = func_04A150(h, (int)d, 1, F32(d, 0x20), F32(d, 4));
        if ((U64(h, 0x960) & 0x10000000000ULL) && r)
            func_0412D0(h, (int)(d + 0x1C));
        if (!r) {
            if (func_04DA70(h, 0, 0, 1, 0.2f, 0.0f))
                F32(PTR(PTR(h, 0x59C), 0x48), 8) = 1.0f;
        }
        s = (float *)(h + 0xA0);
        v = (float *)(a + 0x10);
        F32(a, 0x10) = s[0];
        v[1] = s[1];
        v[2] = s[2];
        S32(v, 0xC) = 0;
        S32(a, 0x14) = 0;
        l = F32(a, 0x10) * F32(a, 0x10) + v[1] * v[1] + v[2] * v[2];
        if (!(l < 2.3841858e-07f)) {
            inv = 1.0f / sqrtf(l);
            F32(a, 0x10) = F32(a, 0x10) * inv;
            v[1] = v[1] * inv;
            v[2] = v[2] * inv;
        }
        S32(a, 0x1C) = 0;
        F32(h, 0x26C) = 1.0f;
        func_048948(h);
    }
        break;
    case 2:
    {
        float o;
        int pa = (int)(h + 0x30);
        char *d;
        char *e;
        int r;
        func_041988(h, 1);
        func_047FC8(h);
        func_0477E0(h, 0, 1);
        ((float *)buf)[0] = F32(pa, 0);
        ((float *)buf)[1] = F32(pa, 4);
        ((float *)buf)[2] = F32(pa, 8);
        func_048F48(h);
        if (func_049B88(0.7f, &o, (float *)pa)) {
            F32(pa, 0) = ((float *)buf)[0];
            F32(pa, 4) = ((float *)buf)[1];
            F32(pa, 8) = ((float *)buf)[2];
            if (F32(h, 0x270) < F32(D_001F4690, 0xC0))
                F32(h, 0x270) = F32(D_001F4690, 0xC0);
        }
        if (F32(h, 0x240) == 0.0f) {
            S16(h, 0x102) = 0;
            func_04DA70(h, 0, 0, 1, 0.125f, 0.0f);
            break;
        }
        if (U64(h, 0x960) & 0x10000000000ULL) {
            d = D_001F4690;
            r = func_04A150(h, (int)d, 1, F32(d, 0x20), F32(d, 4));
            if (r)
                func_0412D0(h, (int)(d + 0x1C));
        } else {
            e = D_001F4638;
            r = func_04A150(h, (int)e, -1, F32(e, 0x3C), F32(e, 4));
        }
        if (!r) {
            if (func_04DA70(h, 0, 0, 1, 0.2f, 0.0f))
                F32(PTR(PTR(h, 0x59C), 0x48), 8) = 1.0f;
        }
        if (S32(h, 0x36C) != 3)
            U64(h, 0x960) |= 0x100000000ULL;
    }
        break;
    case 15:
        F32(h, 0x1B8) = -0.02f;
        func_047FC8(h);
        func_048F48(h);
        {
            int v = S32(D_001F3FAC, 0x24);
            int fl = S32(m, 0x14);
            if (v == 2)
                v = fl & 0x4100;
            else
                v = fl & 0x4000;
            if (v == 0)
            {
                S16(h, 0x102) = 4;
                F32(h, 0x140) = 5.0000997f;
                func_04AD00(h);
            }
            else
            {
                func_04A620(h);
                func_047598(h, 1);
                func_04AD00(h);
            }
        }
        break;
    case 71:
        func_0039F0(20, 0, 1.0f);
    case 3:
    case 53:
        {
            char *pa;
            char *pb;
            char *q;
            float *v;
            int s3;
            int q2;
            int fl;
            int d4;
            int ok;
            long fl8;
            float f;
            float dot;
            float len2;
            float len;
            float inv;

            func_04A490(h, F32(h, 0x120) + F32(h, 0x138));
            func_04A4C0(h);
            if (S32(h, 0x168) == 2)
                U64(h, 0x960) |= 0x8000ULL << 23;
            if (func_04A6C0(h))
                break;
            if (func_04A530(h))
                break;
            func_04A620(h);
            if (func_04A998(h))
                break;

            if (S16(h, 0x100) == 3)
            {
                if (F32(h, 0x130) != 0.0f)
                {
                    f = F32(h, 0x130) - 1.0f;
                    F32(h, 0x130) = f;
                    if (f <= 0.0f)
                        F32(h, 0x130) = 0.0f;
                    d4 = S32(h, 0xD4);
                    if (S16(h, 0x102) == -1)
                    {
                        q2 = S32(D_001F3FAC, 0x24);
                        fl = (q2 == 2 ? d4 & 0x800 : d4 & 0x200);
                        if (fl == ((q2 == 2) ? 0x800 : 0x200))
                        {
                            if (!(U64(h, 0x960) & (1ULL << 56)) && S32(h, 0x5AC) != 0
                                && (0.001f < F32(h, 0x23C) || (*(volatile int *)(h + 0xD4) & 0x10) || 0.0f < F32(h, 0xE0)))
                                S16(h, 0x102) = 14;
                        }
                    }
                }
            }

            func_04AB20(h);
            pa = h + 0x1C4;
            pb = h + 0x200;
            s3 = 0;
            if ((int)(U64(h, 0x960) >> 52) & 1)
            {
                fl8 = 0;
                if (!((U64(h, 0x960) >> 58) & 1)) {
                    ok = (S32(h, 0x9A0) != 1);
                    fl8 = ok;
                }
                if (fl8 & 0xFF)
                {
                    if (S16(h, 0x100) == 0x35)
                    {
                        s3 = 1;
                    }
                    else
                    {
                        v = (float *)(h + 0xA0);
                        dot = F32(pa, 0) * v[0] + F32(pa, 4) * v[1] + F32(pa, 8) * v[2];
                        if (dot < 0.0f)
                            s3 = 1;
                    }
                }
            }
            if (s3)
            {
                func_0135B8(buf, (int)pb, 0);
                func_0135B8(pb, (int)pa, 0);
            }
            else
            {
                func_0135B8(pa, (int)pb, 0);
            }

            func_047FC8(h);
            func_048F48(h);
            if (F32(h, 0x2C0) == 1.0f)
            {
                c03_Copy3((float *)pb, (float *)(pb + 0x10));
                c03_Copy3((float *)(pb + 0x20), (float *)&D_00217E78);
            }

            if (s3)
            {
                func_0135B8(pa, (int)pb, 0);
                func_0135B8(pb, (int)buf, 0);
                if (S16(h, 0x100) != 0x35)
                    F32(pb, 0x30) = 0.05f;
                q = pb + 0x10;
                c03_Copy3((float *)q, (float *)(h + 0xA0));
                S32(q, 0xC) = 0;
                S32(pb, 0x14) = 0;
                len2 = F32(pb, 0x10) * F32(pb, 0x10) + F32(q, 0x4) * F32(q, 0x4)
                     + F32(q, 0x8) * F32(q, 0x8);
                if (!(len2 < 2.384185791015625e-7f))
                {
                    len = sqrtf(len2);
                    inv = 1.0f / len;
                    F32(pb, 0x10) = F32(pb, 0x10) * inv;
                    F32(q, 0x4) = F32(q, 0x4) * inv;
                    F32(q, 0x8) = F32(q, 0x8) * inv;
                }
                S32(pb, 0x1C) = 0;
                F32(h, 0x26C) = 1.0f;
                func_048948(h);
            }

            if (func_07CAB8(S32(h, 0x59C), 0))
                S16(h, 0x102) = 4;
            else if (F32(h, 0x1B8) < 0.0f)
                S16(h, 0x102) = 4;
            break;
        }
    case 54:
        {
            float len2;
            float len;
            float inv;
            float tgt;
            float *src;
            float *dst;

            func_04A490(h, F32(h, 0x120));
            func_04A4C0(h);
            func_04A620(h);
            src = (float *)(h + 0x148);
            dst = (float *)(h + 0x210);
            len2 = src[0] * src[0] + src[1] * src[1] + src[2] * src[2];
            if (!(len2 < 2.384185791015625e-7f))
            {
                len = sqrtf(len2);
                inv = 1.0f / len;
                dst[0] = inv * src[0];
                dst[1] = inv * src[1];
                dst[2] = inv * src[2];
            }
            S32(h, 0x21C) = 0;
            tgt = F32(h, 0x154);
            F32(h, 0x240) = tgt;
            c54_Spring(h, c54_Count(), tgt, F32(h, 0x248), F32(h, 0x24C), F32(h, 0x250));
            func_048EE8(h, (int)dst, F32(h, 0x23C));
            func_04AD00(h);
            F32(h, 0x26C) = 1.0f;
            func_048948(h);
            if (240.004776001f < F32(h, 0xAA0))
                S16(h, 0x102) = 0x2D;
        }
        break;
    case 4: case 64:
        {
            float mc[4];
            int tt;
            int two;
            int s3;
            char *p;
            char *q;
            char *mp;
            float *a;
            float *pf;
            float *d;
            long fl;
            int t;
            float f;
            float k;
            float len2;
            float len;
            float inv;

            func_04A490(h, F32(h, 0x120) + F32(h, 0x138));
            func_04A4C0(h);
            func_04ABE8(h);
            if (func_04AC48(h)) break;
            if (func_04A6C0(h)) break;
            if (func_04A530(h)) break;
            func_04A620(h);
            if (func_04A998(h)) break;
            if (U64(h, 0x960) & (1ULL << 53)) {
                if (func_04AD00(h)) break;
            }
            func_04AA58(h);
            func_047598(h, 1);
            if ((S32(m, 0x18) & 0x8000) && !(U64(h, 0x960) & 0x1200080000000000ULL))
                S16(h, 0x102) = 0x10;
            p = h + 0x1C4;
            q = h + 0x200;
            s3 = 0;
            if (((unsigned)(U64(h, 0x960) >> 52)) & 1) {
                fl = 0;
                if (!((U64(h, 0x960) >> 58) & 1)) {
                    t = (S32(h, 0x9A0) != 1);
                    fl = t;
                }
                if ((fl & 0xFF) && S16(h, 0x100) != 0x40) {
                    a = (float *)(h + 0xA0);
                    pf = (float *)p;
                    if (F32(h, 0x1C4) * a[0] + pf[1] * a[1] + pf[2] * a[2] < 0.0f)
                        s3 = 1;
                }
            }
            if (s3) {
                func_0135B8(buf, q, 0);
                func_0135B8(q, p, 0);
            } else {
                func_0135B8(p, q, 0);
            }
            if (S16(h, 0x100) == 0x40) {
                mp = h + 0xC0;
                if (mp) {
                    f = F32(mp, 0x10);
                    memcpy(mc, mp, 16);
                    if (f != 0.0f) {
                        c04_Copy4((float *)(h + 0x210), mc);
                    }
                    F32(h, 0x26C) = f;
                }
                func_048948(h);
                {
                    int n;
                    float base;
                    float j;
                    float bound;
                    float *acc;
                    float *q2;
                    k = F32(h, 0x248);
                    base = F32(h, 0x240);
                    tt = (int)(D_001EF29C * 59.99880218505859375f);
                    two = 2;
                    n = c04_Min2(&tt, &two);
                    j = F32(h, 0x24C);
                    bound = F32(h, 0x250);
                    acc = &F32(h, 0x23C);
                    q2 = &F32(h, 0x244);
                    if (n > 0) {
                        do {
                            float x;
                            x = (base - *acc) * k;
                            x = x - *q2 * j;
                            *q2 = x;
                            if (bound < x)
                                *q2 = bound;
                            else if (x < -bound)
                                *q2 = -bound;
                            *acc = *acc + *q2;
                            n--;
                        } while (n != 0);
                    }
                }
            } else {
                func_047FC8(h);
            }
            func_048F48(h);
            if (s3) {
                func_0135B8(p, q, 0);
                p = q + 0x10;
                func_0135B8(q, buf, 0);
                pf = (float *)p;
                a = (float *)(h + 0xA0);
                F32(q, 0x30) = 0.05f;
                F32(q, 0x10) = a[0];
                F32(p, 4) = a[1];
                F32(p, 8) = a[2];
                S32(p, 0xC) = 0;
                S32(q, 0x14) = 0;
                len2 = F32(q, 0x10) * F32(q, 0x10) + pf[1] * pf[1]
                     + pf[2] * pf[2];
                if (!(len2 < 2.384185791015625e-7f)) {
                    len = sqrtf(len2);
                    inv = 1.0f / len;
                    F32(q, 0x10) = F32(q, 0x10) * inv;
                    F32(p, 4) = F32(p, 4) * inv;
                    F32(p, 8) = F32(p, 8) * inv;
                }
                S32(q, 0x1C) = 0;
                F32(h, 0x26C) = 1.0f;
                func_048948(h);
            }
            func_04AD00(h);
            if (240.004776001f < F32(h, 0xAA0))
                S16(h, 0x102) = 0x2D;
        }
        break;
    case 5: {
        int two;
        int t;
        int n;
        float k;
        float a5;
        float a4;
        float a2;
        float *acc;
        float *q;
        S32(h, 0x240) = 0;
        k = F32(h, 0x240);
        t = (int)(D_001EF29C * 59.998802185058594f);
        a5 = F32(h, 0x248) * 1.5f;
        two = 2;
        n = c05_Min(&t, &two);
        a4 = F32(h, 0x24C);
        a2 = F32(h, 0x250);
        acc = &F32(h, 0x23C);
        q = &F32(h, 0x244);
        if (n > 0) {
            do {
                float x;
                x = (k - *acc) * a5;
                x = x - *q * a4;
                *q = x;
                if (a2 < x)
                    *q = a2;
                else if (x < -a2)
                    *q = -a2;
                *acc = *acc + *q;
                n--;
            } while (n != 0);
        }
        func_048F48(h);
        F32(h, 0x144) = F32(h, 0x144) - 0.0333333351f;
        if (F32(h, 0x144) <= 0.0f) {
            func_047FC8(h);
            func_0477E0(h, 1, 0);
            if (0.00999999978f < F32(h, 0x240)) {
                if (F32(h, 0x144) <= 0.0f)
                    S16(h, 0x102) = 2;
            }
        }
        if (func_07CAB8(S32(h, 0x59C), 0) != 0)
            S16(h, 0x102) = 0;
        func_041988(h, 1);
        break;
    }
#define vec ((float *)buf)
    case 58:
    {
        float r = func_07CA90(S32(h, 0x59C));
        float vA[4];
        float vB[8];
        float w, ret, d2, L, sc, ax, ay, az;
        float dv[3];
        int n;
        float *e;

        if (r <= 0.2f) {
            float t = r / 0.2f;
            float *dst;
            int p, q;
            c58_Blend3(h, t);
            dst = &F32(h, 0x30);
            p = (int)(h + 0x174);
            q = (int)(h + 0x210);
            F32(q, 0) = -F32(p, 0);
            F32(q, 4) = -F32(p, 4);
            F32(q, 8) = -F32(p, 8);
            F32(h, 0x240) = 0.13f;
            vec[0] = F32(h, 0x30);
            vec[1] = dst[1] + 0.75f;
            vec[2] = dst[2];
            vec[3] = 0.6f;
            ret = func_01F918((int)vA, (int)vB, (int)vec, 0x68, 0, 0, 0.6f);
            w = vec[3];
            if (__builtin_fabsf(ret - w) > 1e-4f) {
                dv[0] = vec[0] - vA[0];
                dv[1] = vec[1] - vA[1];
                dv[2] = vec[2] - vA[2];
                e = (float *)&D_00217E78;
                d2 = dv[0] * dv[0] + dv[1] * dv[1] + dv[2] * dv[2];
                if (d2 < 2.384185791015625e-07f) {
                    int pd = (int)dv;
                    dv[0] = e[0];
                    F32(pd, 4) = e[1];
                    dv[2] = e[2];
                } else {
                    L = sqrtf(d2);
                    sc = w / L;
                    dv[0] = sc * dv[0];
                    dv[1] = sc * dv[1];
                    dv[2] = sc * dv[2];
                }
                ax = vA[0] + dv[0];
                ay = vA[1] + dv[1];
                az = vA[2] + dv[2];
                F32(h, 0x184) = F32(h, 0x184) + (ax - F32(h, 0x30));
                F32(h, 0x18C) = F32(h, 0x18C) + (az - F32(h, 0x38));
                vec[0] = ax;
                vec[2] = az;
                vec[1] = ay;
                n = ((int *)vB)[5];
                if (n == 2) {
                    F32(h, 0x188) = F32(h, 0x188) + (ay - (F32(h, 0x34) + 0.75f));
                }
            }
        } else {
            int p, q;
            func_04A490(h, F32(h, 0x120) + F32(h, 0x138));
            func_04A4C0(h);
            p = (int)(h + 0x174);
            q = (int)(h + 0x210);
            F32(q, 0) = F32(p, 0);
            F32(q, 4) = F32(p, 4);
            F32(q, 8) = F32(p, 8);
            F32(q, 12) = F32(p, 12);
            F32(h, 0x240) = 0.13f;
            c58_Spring(h, (int)(D_001EF29C * 59.998802185058594f), 0.13f);
            func_048EE8(h, (int)&F32(h, 0x174), F32(h, 0x23C));
            if (func_07CAB8((char *)S32(h, 0x59C), 0) != 0) {
                S32(h, 0x140) = 0;
                S16(h, 0x102) = 4;
                S32(h, 0x138) = 0;
            }
        }
        F32(h, 0x248) = 0.05f;
        F32(h, 0x26C) = 1.0f;
        func_048948(h);
        c58_Spring(h, (int)(D_001EF29C * 59.998802185058594f), F32(h, 0x240));
    }
    break;
#undef vec
    case 6: {
        int s3;
        float dot;
        float len2;
        float len;
        float inv;
        float *g;
        float *q;
        float *a3;
        long f;
        int t;

        char *pa = h + 0x1C4;
        char *pb = h + 0x200;

        s3 = 0;
        func_04A490(h, F32(h, 0x120) + F32(h, 0x138));
        func_04A4C0(h);
        if ((int)(U64(h, 0x960) >> 52) & 1) {
            f = 0;
            if (!((int)(U64(h, 0x960) >> 58) & 1)) {
                t = (S32(h, 0x9A0) != 1);
                f = t;
            }
            if (f & 0xFF) {
                g = (float *)(h + 0xA0);
                a3 = (float *)pa;
                dot = F32(h, 0x1C4) * F32(h, 0xA0) + a3[1] * g[1] + a3[2] * g[2];
                if (dot < 0.0f)
                    s3 = 1;
            }
        }
        if (s3) {
            func_0135B8(buf, pb, 0);
            func_0135B8(pb, pa, 0);
        } else {
            func_0135B8(pa, pb, 0);
        }
        func_04A620(h);
        func_047FC8(h);
        func_048F48(h);
        if (s3) {
            func_0135B8(pa, pb, 0);
            func_0135B8(pb, buf, 0);
            g = (float *)(h + 0xA0);
            q = (float *)(pb + 0x10);
            q[0] = g[0];
            q[1] = g[1];
            q[2] = g[2];
            q[3] = 0;
            F32(pb, 0x30) = 0.05f;
            S32(pb, 0x14) = 0;
            len2 = q[0] * q[0] + q[1] * q[1] + q[2] * q[2];
            if (!(len2 < 2.384185791015625e-07f)) {
                len = sqrtf(len2);
                inv = 1.0f / len;
                q[0] = q[0] * inv;
                q[1] = q[1] * inv;
                q[2] = q[2] * inv;
            }
            S32(pb, 0x1C) = 0;
            F32(h, 0x26C) = 1.0f;
            func_048948(h);
        }
        func_04AD00(h);
        func_04AA58(h);
        if (func_04A998(h)) {
            S32(h, 0x138) = 0;
            break;
        }
        if (S16(h, 0x102) != -1) {
            S32(h, 0x138) = 0;
            break;
        }
        if (!func_07CAB8(PTR(h, 0x59C), 0))
            break;
        S32(h, 0x140) = 0;
        S16(h, 0x102) = 4;
        S32(h, 0x138) = 0;
    } break;
    case 16:
        {
            float f1;
            float f2;
            float f4;
            float lim;
            float d;
            float *px;
            float *pv2;
            float *pv;
            int two;
            int t;
            int cnt;
            int r;

            S32(h, 0x240) = 0;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            two = 2;
            cnt = c16_Min(&t, &two);
            f1 = F32(h, 0x240);
            f4 = F32(h, 0x24C);
            f2 = F32(h, 0x248) * 1.5f;
            lim = F32(h, 0x250);
            px = (float *)(h + 0x23C);
            pv = (float *)(h + 0x244);
            if (cnt > 0)
            do
            {
                d = (f1 - *px) * f2 - *pv * f4;
                *pv = d;
                if (d > lim)
                    *pv = lim;
                else if (d < -lim)
                    *pv = -lim;
                *px = *px + *pv;
                cnt--;
            } while (cnt != 0);
            func_04A490(h, F32(h, 0x120));
            func_04A4C0(h);
            func_047FC8(h);
            func_048F48(h);
            if (func_07CA90((int)PTR(h, 0x59C)) > 0.23333333432674408f) {
                S16(h, 0x102) = 0x11;
                F32(PTR(PTR(h, 0x59C), 0x48), 8) = 0.1f;
            }
        } break;
    case 17:
        {
            float f1;
            float f2;
            float f4;
            float lim;
            float d;
            float *px;
            float *pv;
            int two;
            int t;
            int cnt;
            int r;

            S32(h, 0x240) = 0;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            two = 2;
            cnt = c17_Min(&t, &two);
            f1 = F32(h, 0x240);
            f2 = F32(h, 0x248) * 1.5f;
            f4 = F32(h, 0x24C);
            lim = F32(h, 0x250);
            px = (float *)(h + 0x23C);
            pv = (float *)(h + 0x244);
            if (cnt > 0)
            do
            {
                d = (f1 - *px) * f2 - *pv * f4;
                *pv = d;
                if (d > lim)
                    *pv = lim;
                else if (d < -lim)
                    *pv = -lim;
                *px = *px + *pv;
                cnt--;
            } while (cnt != 0);
            func_04A490(h, F32(h, 0x120));
            func_04A4C0(h);
            func_047FC8(h);
            func_048F48(h);
            r = func_04B390(h);
            if (r != 0) {
                if (r == 2) {
                    func_03C4F8(h);
                } else {
                    S16(h, 0x102) = 0x12;
                    F32(PTR(PTR(h, 0x59C), 0x48), 8) = 1.0f;
                }
            }
            func_04AD00(h);
        } break;
    case 18:
        {
            float f1;
            float f2;
            float f4;
            float lim;
            float d;
            float *px;
            float *pv;
            int two;
            int t;
            int cnt;
            int r;

            S32(h, 0x240) = 0;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            two = 2;
            cnt = c18_Min(&t, &two);
            f1 = F32(h, 0x240);
            f2 = F32(h, 0x248) * 1.5f;
            f4 = F32(h, 0x24C);
            lim = F32(h, 0x250);
            px = (float *)(h + 0x23C);
            pv = (float *)(h + 0x244);
            if (cnt > 0)
            do
            {
                d = (f1 - *px) * f2 - *pv * f4;
                *pv = d;
                if (d > lim)
                    *pv = lim;
                else if (d < -lim)
                    *pv = -lim;
                *px = *px + *pv;
                cnt--;
            } while (cnt != 0);
            func_04A490(h, F32(h, 0x120));
            func_04A4C0(h);
            func_047FC8(h);
            func_048F48(h);
            func_04AD00(h);
            if (F32(h, 0xAA0) > 240.00477600097656f)
                S16(h, 0x102) = 0x2D;
            if (S16(h, 0x102) == 5)
                S16(h, 0x102) = 0x13;
        } break;
    case 19: {
        int two;
        int t;
        int n;
        float k;
        float a5;
        float a4;
        float a2;
        float *acc;
        float *q;
        S32(h, 0x240) = 0;
        k = F32(h, 0x240);
        t = (int)(D_001EF29C * 59.998802185058594f);
        a5 = F32(h, 0x248) * 1.5f;
        two = 2;
        n = c19_Min(&t, &two);
        a4 = F32(h, 0x24C);
        a2 = F32(h, 0x250);
        acc = &F32(h, 0x23C);
        q = &F32(h, 0x244);
        if (n > 0) {
            do {
                float x;
                x = (k - *acc) * a5;
                x = x - *q * a4;
                *q = x;
                if (a2 < x)
                    *q = a2;
                else if (x < -a2)
                    *q = -a2;
                *acc = *acc + *q;
                n--;
            } while (n != 0);
        }
        F32(h, 0x144) = F32(h, 0x144) - 0.0333333351f;
        if (F32(h, 0x144) <= 0.0f) {
            U64(h, 0x960) |= 0x8000ULL << 24;
            func_047FC8(h);
            func_0477E0(h, 1, 0);
            if (0.00999999978f < F32(h, 0x240)) {
                if (F32(h, 0x144) <= 0.0f)
                    S16(h, 0x102) = 2;
            }
        }
        if (func_07CAB8(S32(h, 0x59C), 0) != 0)
            S16(h, 0x102) = 0;
        func_041988(h, 1);
        break;
    }
    case 14: {
        int t;
        int two;
        int n;
        float k;
        float a5;
        float a4;
        float a2;
        float *acc;
        float *q;
        func_07CA90(S32(h, 0x59C));
        F32(h, 0x1B8) = F32(h, 0x1B8) + F32(h, 0x124);
        F32(h, 0x138) = F32(h, 0x124) - F32(h, 0x120);
        if (F32(h, 0x1B8) < -0.3799999952f)
            F32(h, 0x1B8) = -0.3799999952f;
        if (F32(h, 0x1B8) < 0.0f) {
            if ((S32(h, 0x168) ^ 2) != 0)
                F32(h, 0x140) = 10.000200271606445f;
            S32(h, 0x168) = 2;
        }
        func_048F48(h);
        if (func_04AD00(h) != 0)
            break;
        func_04A620(h);
        acc = &F32(h, 0x23C);
        q = &F32(h, 0x244);
        k = D_001F45EC;
        F32(h, 0x240) = k;
        a5 = F32(h, 0x248);
        a4 = F32(h, 0x24C);
        a2 = F32(h, 0x250);
        two = 2;
        t = (int)(D_001EF29C * 59.998802185058594f);
        n = c14_Min(&t, &two);
        if (n > 0) {
            do {
                float x;
                x = (k - *acc) * a5;
                x = x - *q * a4;
                *q = x;
                if (a2 < x)
                    *q = a2;
                else if (x < -a2)
                    *q = -a2;
                *acc = *acc + *q;
                n--;
            } while (n != 0);
        }
        if (func_07CAB8(S32(h, 0x59C), 0) != 0)
            S16(h, 0x102) = 4;
        break;
    }
    case 7: case 8: {
        int c2;
        float cur;
        int two;
        float dv;
        int t;
        int n;
        float k;
        float a5;
        float a4;
        float a2;
        float *acc;
        float *q;
        if (S16(h, 0x100) == 7)
            F32(h, 0x1B8) = F32(h, 0x1B8) + F32(h, 0x120);
        else
            F32(h, 0x1B8) = F32(h, 0x1B8) + F32(h, 0x124);
        {
            float lo = -0.3799999952f;
            if (F32(h, 0x1B8) < lo)
                F32(h, 0x1B8) = lo;
        }
        if (F32(h, 0x1B8) < 0.0f) {
            if ((S32(h, 0x168) ^ 2) != 0)
                F32(h, 0x140) = 12.000240325927734f;
            S32(h, 0x168) = 2;
        }
        c2 = 2;
        if (S32(h, 0x168) == c2) {
            U64(h, 0x960) |= 0x8000ULL << 23;
        }
        func_047FC8(h);
        func_048F48(h);
        func_04AA58(h);
        if (func_04AD00(h) != 0)
            break;
        func_04A620(h);
        if (S16(h, 0x100) == 7) {
            if (func_07CAB8(S32(h, 0x59C), 0) != 0)
                S16(h, 0x102) = 4;
            break;
        }
        k = D_001F45EC;
        F32(h, 0x240) = k;
        two = c2;
        t = (int)(D_001EF29C * 59.998802185058594f);
        n = c07_Min(&t, &two);
        a5 = F32(h, 0x248);
        a4 = F32(h, 0x24C);
        a2 = F32(h, 0x250);
        acc = &F32(h, 0x23C);
        q = &F32(h, 0x244);
        if (n > 0) {
            do {
                float x;
                x = (k - *acc) * a5;
                x = x - *q * a4;
                *q = x;
                if (a2 < x)
                    *q = a2;
                else if (x < -a2)
                    *q = -a2;
                *acc = *acc + *q;
                n--;
            } while (n != 0);
        }
        break;
    }
    case 36: {
        float f;
        f = func_07CA90(S32(h, 0x59C));
        if (f >= 1.16666663f) {
            func_047FC8(h);
            func_0477E0(h, 1, 0);
            if (F32(h, 0x240) > 0.00999999978f)
                S16(h, 0x102) = 2;
            if (f < 2.33333325f) {
                F32((char *)S32((char *)S32(h, 0x59C), 0x48), 0x8) = 0.200000003f;
            } else {
                F32((char *)S32((char *)S32(h, 0x59C), 0x48), 0x8) = 1.0f;
            }
        }
        if (func_07CAB8((char *)S32(h, 0x59C), 0) != 0)
            S16(h, 0x102) = 0;
        func_041988(h, 0);
        break;
    }
    case 9: {
        float f21;
        f21 = func_07CA90(S32(h, 0x59C));
        if (PTR(h, 0x5A4)) {
            long f = 0;
            if (U8(h, 0x9CD)) {
                int t;
                t = (S32(h, 0x9A0) == 1);
                f = t;
            }
            if (f & 0xFF) {
                if (S32(h, 0x9BC) != 1)
                    func_131468(PTR(h, 0x5A4));
                if (func_07CE40(PTR(h, 0x5A4)) != 3) {
                    if (!func_088BA8(PTR(PTR(h, 0x5A4), 0x48))) {
                        func_07CB58(PTR(h, 0x5A4), 3, 0.0f);
                        F32(PTR(PTR(h, 0x5A4), 0x48), 8) = 1.6000000238f;
                    }
                }
            }
        }
        if (f21 < 0.4000000059604645f) {
            F32(h, 0x230) = 0.150000006f;
            func_047FC8(h);
        }
        if (f21 >= 0.4000000059604645f && f21 < 0.6666666865348816f) {
            int two;
            int t;
            int n;
            float a248, a24c, a250;
            float *pa, *pb;
            F32(h, 0x240) = 0.07999999821186066f;
            two = 2;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            n = *(t > 1 ? &t : &two);
            a248 = F32(h, 0x248);
            a24c = F32(h, 0x24C);
            a250 = F32(h, 0x250);
            pa = (float *)(h + 0x23C);
            pb = (float *)(h + 0x244);
            if (n > 0) {
                do {
                    float v = (0.07999999821186066f - *pa) * a248 - *pb * a24c;
                    *pb = v;
                    if (a250 < v)
                        *pb = a250;
                    else if (v < -a250)
                        *pb = -a250;
                    *pa = *pa + *pb;
                    n--;
                } while (n != 0);
            }
        } else {
            int two;
            int t;
            int n;
            float k;
            float a248, a24c, a250;
            float *pa, *pb;
            S32(h, 0x240) = 0;
            k = F32(h, 0x240);
            two = 2;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            n = *(t > 1 ? &t : &two);
            a248 = F32(h, 0x248) * 1.5f;
            a24c = F32(h, 0x24C);
            a250 = F32(h, 0x250);
            pa = (float *)(h + 0x23C);
            pb = (float *)(h + 0x244);
            if (n > 0) {
                do {
                    float v = (k - *pa) * a248 - *pb * a24c;
                    *pb = v;
                    if (a250 < v)
                        *pb = a250;
                    else if (v < -a250)
                        *pb = -a250;
                    *pa = *pa + *pb;
                    n--;
                } while (n != 0);
            }
        }
        func_048F48(h);
        func_041988(h, 1);
        if (f21 >= 0.6999999880791016f && f21 <= 1.0666667222976685f) {
            if (S32(m, 0x18) & 0x8000)
                U64(h, 0x960) |= 1ULL << 59;
            if ((U64(h, 0x960) & (1ULL << 59)) != 0 && f21 > 0.800000011920929f) {
                S16(h, 0x102) = 10;
                break;
            }
        }
        if (func_07CAB8(PTR(h, 0x59C), 0))
            S16(h, 0x102) = 0;
        break;
    }
    case 10: {
        float f21;
        f21 = func_07CA90(S32(h, 0x59C));
        if (!U8(h, 0x9CE) && f21 > 0.0666666701f) {
            U8(h, 0x9CE) = 1;
            if (PTR(h, 0x5A4)) {
                func_07CB58(PTR(h, 0x5A4), 3, 0.0f);
                F32(PTR(PTR(h, 0x5A4), 0x48), 8) = 1.6000000238f;
            }
        }
        if (f21 < 0.266666681f) {
            F32(h, 0x230) = 0.150000006f;
            func_047FC8(h);
        }
        if (f21 >= 0.266666681f && f21 < 0.533333361f) {
            float k = 0.0799999982f;
            int two;
            int t;
            int n;
            float a248, a24c, a250;
            float *pa, *pb;
            F32(h, 0x240) = 0.0799999982f;
            two = 2;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            n = *(t > 1 ? &t : &two);
            a248 = F32(h, 0x248);
            a24c = F32(h, 0x24C);
            a250 = F32(h, 0x250);
            pa = (float *)(h + 0x23C);
            pb = (float *)(h + 0x244);
            if (n > 0) {
                do {
                    float v = (0.0799999982f - *pa) * a248 - *pb * a24c;
                    *pb = v;
                    if (a250 < v)
                        *pb = a250;
                    else if (v < -a250)
                        *pb = -a250;
                    *pa = *pa + *pb;
                    n--;
                } while (n != 0);
            }
        } else {
            int two;
            int t;
            int n;
            float k;
            float a248, a24c, a250;
            float *pa, *pb;
            S32(h, 0x240) = 0;
            k = F32(h, 0x240);
            two = 2;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            n = *(t > 1 ? &t : &two);
            a248 = F32(h, 0x248) * 1.5f;
            a24c = F32(h, 0x24C);
            a250 = F32(h, 0x250);
            pa = (float *)(h + 0x23C);
            pb = (float *)(h + 0x244);
            if (n > 0) {
                do {
                    float v = (k - *pa) * a248 - *pb * a24c;
                    *pb = v;
                    if (a250 < v)
                        *pb = a250;
                    else if (v < -a250)
                        *pb = -a250;
                    *pa = *pa + *pb;
                    n--;
                } while (n != 0);
            }
        }
        func_048F48(h);
        func_041988(h, 1);
        if (f21 >= 0.333333343f && f21 <= 0.899999976f) {
            if (S32(m, 0x18) & 0x8000)
                U64(h, 0x960) |= 1ULL << 59;
            if ((U64(h, 0x960) & (1ULL << 59)) != 0 && f21 > 0.666666687f) {
                S16(h, 0x102) = 11;
                break;
            }
        }
        if (func_07CAB8(PTR(h, 0x59C), 0))
            S16(h, 0x102) = 0;
        break;
    }
    case 11: {
        float r;
        float *px;
        float *pv;

        r = func_07CA90(S32(h, 0x59C));
        if (U8(h, 0x9CE) == 0 && 0.20000000298023224f < r) {
            U8(h, 0x9CE) = 1;
            if (PTR(h, 0x5A4) != 0) {
                func_07CB58(PTR(h, 0x5A4), 3, 0.0f);
                F32(PTR(PTR(h, 0x5A4), 0x48), 8) = 1.600000023841858f;
            }
        }
        if (r < 0.1666666716337204f) {
            F32(h, 0x230) = 0.15000000596046448f;
            func_047FC8(h);
        }
        if (0.1666666716337204f <= r && r < 0.6000000238418579f) {
            int t;
            int two;
            int n;
            float tgt;
            float k1;
            float k2;
            float lim;
            float c;

            px = (float *)(h + 0x23C);
            F32(h, 0x240) = 0.07999999821186066f;
            two = 2;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            k1 = F32(h, 0x248);
            k2 = F32(h, 0x24C);
            lim = F32(h, 0x250);
            n = c11_Min(&t, &two);
            pv = (float *)(h + 0x244);
            if (n > 0) {
                do {
                    c = (0.07999999821186066f - *px) * k1 - *pv * k2;
                    *pv = c;
                    if (lim < c)
                        *pv = lim;
                    else if (c < -lim)
                        *pv = -lim;
                    *px = *px + *pv;
                    n--;
                } while (n != 0);
            }
        } else {
            int t;
            int two;
            int n;
            float tgt;
            float k1;
            float k2;
            float lim;
            float c;

            S32(h, 0x240) = 0;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            tgt = F32(h, 0x240);
            two = 2;
            px = (float *)(h + 0x23C);
            k1 = F32(h, 0x248) * 1.5f;
            pv = (float *)(h + 0x244);
            k2 = F32(h, 0x24C);
            lim = F32(h, 0x250);
            n = c11_Min(&t, &two);
            if (n > 0) {
                do {
                    c = (tgt - *px) * k1 - *pv * k2;
                    *pv = c;
                    if (lim < c)
                        *pv = lim;
                    else if (c < -lim)
                        *pv = -lim;
                    *px = *px + *pv;
                    n--;
                } while (n != 0);
            }
        }
        func_048F48(h);
        func_041988(h, 1);
        if (func_07CAB8(S32(h, 0x59C), 0) != 0)
            S16(h, 0x102) = 0;
    } break;
    case 20: {
        float r;
        int v;
        int t;
        int two;
        int n;
        float x;
        float z;
        float s;
        float tgt;
        float k1;
        float k2;
        float lim;
        float c;
        float *px;
        float *pv;
        int pa;

        func_041988(h, 1);
        r = func_07CA90(S32(h, 0x59C));
        v = func_088BA8(PTR(PTR(h, 0x59C), 0x48));
        if (v == 0 && 0.8333333134651184f < r) {
            func_047FC8(h);
            func_0477E0(h, 1, 0);
            if (0.00999999977648258f < F32(h, 0x240))
                S16(h, 0x102) = 2;
        } else {
            F32(h, 0x26C) = 1.0f;
            if (r < 0.4000000059604645f)
                F32(h, 0x240) = 0.05000000074505806f;
            else
                S32(h, 0x240) = 0;
            t = (int)(D_001EF29C * 59.99880218505859375f);
            two = 2;
            tgt = F32(h, 0x240);
            px = (float *)(h + 0x23C);
            k1 = F32(h, 0x248);
            pv = (float *)(h + 0x244);
            k2 = F32(h, 0x24C);
            lim = F32(h, 0x250);
            n = c20_Min(&t, &two);
            pa = (int)(h + 0x974);
            if (n > 0) {
                do {
                    c = (tgt - *px) * k1 - *pv * k2;
                    *pv = c;
                    if (lim < c)
                        *pv = lim;
                    else if (c < -lim)
                        *pv = -lim;
                    *px = *px + *pv;
                    n--;
                } while (n != 0);
            }
            x = F32(h, 0x974);
            ((float *)buf)[0] = x;
            ((float *)buf)[1] = F32(pa, 4);
            z = F32(pa, 8);
            ((float *)buf)[2] = z;
            S32(buf, 0x4) = 0;
            S32(buf, 0xC) = 0;
            s = x * x + ((float *)buf)[1] + z * z;
            if (!(s < 2.384185791015625e-07f)) {
                float inv = 1.0f / sqrtf(s);
                ((float *)buf)[0] = ((float *)buf)[0] * inv;
                ((float *)buf)[1] = ((float *)buf)[1] * inv;
                ((float *)buf)[2] = ((float *)buf)[2] * inv;
            }
            func_048EE8(h, (int)buf, F32(h, 0x23C));
        }
        if (func_07CAB8(S32(h, 0x59C), 0) != 0)
            S16(h, 0x102) = 0;
    } break;
    case 21: {
        int two;
        int t;
        int n;
        float r;
        float tgt;
        float k1;
        float k2;
        float lim;
        float c;
        float x;
        float y;
        float z;
        float *px;
        float *pv;
        int pa;

        func_04A490(h, F32(h, 0x120));
        func_04A4C0(h);
        F32(h, 0x26C) = 1.0f;
        r = func_07CA90(S32(h, 0x59C));
        if (r < 0.3333333432674408f)
            F32(h, 0x240) = 0.05000000074505806f;
        else
            S32(h, 0x240) = 0;
        t = (int)(D_001EF29C * 59.99880218505859375f);
        two = 2;
        tgt = F32(h, 0x240);
        px = (float *)(h + 0x23C);
        k1 = F32(h, 0x248);
        pv = (float *)(h + 0x244);
        k2 = F32(h, 0x24C);
        lim = F32(h, 0x250);
        n = c21_Min(&t, &two);
        pa = (int)(h + 0x974);
        if (n > 0) {
            do {
                c = (tgt - *px) * k1 - *pv * k2;
                *pv = c;
                if (lim < c)
                    *pv = lim;
                else if (c < -lim)
                    *pv = -lim;
                *px = *px + *pv;
                n--;
            } while (n != 0);
        }
        ((float *)buf)[0] = F32(h, 0x974);
        ((float *)buf)[1] = F32(pa, 4);
        ((float *)buf)[2] = F32(pa, 8);
        S32(buf, 0xC) = 0;
        func_048EE8(h, (int)buf, F32(h, 0x23C));
        func_04AD00(h);
        if (func_07CAB8(S32(h, 0x59C), 0) == 0)
            break;
        S32(h, 0x140) = 0;
        S16(h, 0x102) = 4;
    } break;
    case 13:
        func_05D9F8(h);
        return;
    case 22: {
        long f = 0;
        int t;
        if (PTR(h, 0x5A4) != 0 && U8(h, 0x9CD) != 0) {
            t = S32(h, 0x9A0) == 1;
            f = t;
        }
        if (f & 0xFF) {
            if (func_07CE40(PTR(h, 0x5A4)) != 4 && func_088BA8(PTR(PTR(h, 0x5A4), 0x48)) == 0) {
                func_07CD28(PTR(h, 0x5A4), 4, 0, 1, 0.2f, 0.0f);
            }
        }
        func_04E7A8(h);
        func_048F68(h);
        return;
    }
    case 24:
        func_04FE40(h);
        func_048F68(h);
        return;
    case 25:
        func_050F00(h);
        func_048F68(h);
        return;
    case 55:
        U64(h, 0x968) &= ~8;
        func_057E20(h);
        return;
    case 26:
        func_0518D0(h);
        return;
    case 27:
        func_053630(h);
        break;
    case 31:
        U64(h, 0x968) &= ~8;
        func_054430(h);
        return;
    case 34:
        func_064FF8(h);
        return;
    case 33:
        func_063628(h);
        return;
    case 37:
        func_0661A8(h);
        return;
    case 35: {
        float xy[2];
        int fl;
        if (S16(h, 0x102) != -1) {
            func_06AA40(h, 0);
            return;
        }
        func_06AE78(h, &xy[0], &xy[1]);
        func_0494C8(h, 0x68, 0, xy[0], xy[1], 0.0f);
        if (PTR(h, 0x5A4)) {
            func_06A798(h, PTR(h, 0x5A4));
        } else {
            func_06A798(h, 0);
        }
        if (D_001F4614 != 0 && PTR(h, 0x5A4) != 0) {
            fl = S32(h, 0xD8);
            if (S32(D_001F3FAC, 0x24) == 2 ? (fl & 0x2200) : (fl & 0x2000)) {
                if (func_0250E8(S32(h, 0x9A0), -1)) {
                    if (!func_023CC8(h)) {
                        char *p = PTR(h, 0x5A4);
                        if (D_001F4614 != 0) {
                            func_0809D0(p, D_001F4614, 0, 0, 0, 0, 0, 1,
                                        F32(D_001F4614, 0x14), F32(D_001F4614, 0x18),
                                        F32(D_001F4614, 0x1C), F32(D_001F4614, 0x20));
                        }
                    }
                }
            }
        }
        if (S32(h, 0x9A0) == 0x10) {
            fl = S32(h, 0xD4);
            if (S32(D_001F3FAC, 0x24) == 2 ? (fl & 0x2200) : (fl & 0x2000)) {
                if (PTR(h, 0x5A4) != 0 && func_17CB10(PTR(h, 0x5A4))) {
                    func_06AA40(h, 0);
                    S16(h, 0x102) = 0x25;
                    S8(h, 0x9CF) = 1;
                    return;
                }
            }
        }
        if (PTR(h, 0x5A4) != 0 && S32(h, 0x9A0) == 1 && (S32(h, 0xD4) & 0x8000)) {
            func_1C7618(PTR(h, 0x5A4));
        }
        func_041988(h, 0);
        if (S16(h, 0x102) != -1) {
            func_06AA40(h, 0);
            return;
        }
        if (func_06AA08(h)) {
            S16(h, 0x102) = 0;
            return;
        }
        U64(h, 0x960) = (U64(h, 0x960) & ~(1ULL << 37)) | ((unsigned long long)(func_06AE60(h) & 1) << 37);
        return;
    }
    case 41: {
        float z;
        float t;
        float *v;
        char *s;
        int d1;
        char *d2;
        S32(h, 0x220) = 0;
        z = F32(h, 0x220);
        F32(h, 0x244) = z;
        F32(h, 0x240) = z;
        F32(h, 0x23C) = z;
        func_0036E8(100, 0, 10.0f, 0.0500000045f);
        func_003888(100, 0, 0.75f, 0.00833333377f);
        t = F32(h, 0xAD8) - 1.0f;
        F32(h, 0xAD8) = t;
        if (t <= 30.0000019f) {
            func_0A6000(0, 0xFF000000, 0x20, 0x20, 3, 0);
        }
        if (!(F32(h, 0xAD8) <= z)) {
            break;
        }
        F32(h, 0xAD8) = z;
        if (D_001F4728 != 0) {
            F32(h, 0x30) = F32(D_001F4728, 0x30);
            F32(h, 0x38) = F32(D_001F4728, 0x38);
        }
        s = h + 0xAFC;
        d1 = (int)(h + 0x200);
        d2 = h + 0x210;
        F32(d1, 0) = F32(s, 0);
        F32(d1, 4) = F32(s, 4);
        F32(d1, 8) = F32(s, 8);
        F32(d1, 0xC) = F32(s, 0xC);
        F32(d2, 0) = F32(s, 0);
        F32(d2, 4) = F32(s, 4);
        F32(d2, 8) = F32(s, 8);
        F32(d2, 0xC) = F32(s, 0xC);
        F32(h, 0x25C) = z;
        F32(h, 0x258) = z;
        F32(h, 0x254) = z;
        F32(h, 0x2E0) = F32(h, 0x34);
        F32(h, 0x2DC) = F32(h, 0x34);
        F32(h, 0x2E4) = z;
        S32(h, 0x168) = 0;
        F32(buf, 0) = F32(d1, 0);
        F32(buf, 4) = F32(d1, 4);
        F32(buf, 8) = F32(d1, 8);
        F32(buf, 4) = z;
        func_0038B8((float *)buf, 100, 1.0f, 3);

        func_003970(100, 3, 1.0f);
        func_04C1D0(h);
        break;
    }
    case 39:
        if (func_07CAB8(PTR(h, 0x59C), 0)) {
            S16(h, 0x102) = 0x26;
        }
        break;
    case 42:
        if (func_07CAB8(PTR(h, 0x59C), 0)) {
            S16(h, 0x100) = 0x2F;
            F32(h, 0xAD8) = 10.0002003f;
        }
        break;
    case 47:
        func_0A6000(0, 0xFF000000, 0x20, 0x20, 3, 0);
        if (func_0A6038(0) == 0) {
            break;
        }
        func_04BD18(h);
        S32(h, 0x96C) = 0;
        S16(h, 0x102) = 0;
        func_04DAA0(h, 0, F32(h, 0x96C));
        func_04C1D0(h);
        break;
    case 44: {
        char *p;
        func_041EC0(h);
        p = PTR(h, 0x59C);
        if (func_013FE0(h + 0x30, h + 0x1B4, 0x228, 0x200, 0.4f, 0.012000002f)) {
            func_04DA70(h, 6, 0, 1, 0.125f, 0.0f);
        }
        if (func_07CE40(p) == 6) {
            if (func_07CAB8(PTR(h, 0x59C), 0)) {
                func_04DA70(h, 0x3E, 0, 1, 0.125f, 0.0f);
            }
        }
    }
    case 45: {
        long f;
        int t;
        F32(PTR(h, 0x59C), 0x70) = F32(PTR(h, 0x59C), 0x70) + 1.0f;
        if (!(F32(PTR(h, 0x59C), 0x70) < 60.0000038f)) {
            f = 0;
            func_01A800((int)buf);
            if (S32(buf, 0) == 6) {
                t = func_0BC280() != 0;
                f = t;
            }
            if (f & 0xFF) {
                func_01A828(4, 0);
                func_0CA018(0x14);
            }
            func_0A6000(0, 0xFF000000, 0x20, 0x20, 3, 0);
            if (func_0A6038(0)) {
                S32(h, 0x96C) = 0;
                S16(h, 0x102) = 0;
                func_04DAA0(h, 0, F32(h, 0x96C));
                func_001088(0, (int)D_00003008, 0);
                func_04C1D0(h);
            }
        }
    } break;
    case 43:
        if (func_07CE40(PTR(h, 0x59C)) != 0x3D)
            func_04DA70(h, 0x3D, 0, 1, 0.125f, 0.0f);
        if (func_07CA90((int)PTR(h, 0x59C)) >= 0.8f) {
            func_0A6000(0, 0xFF000000, 0x20, 0x20, 3, 0);
            if (func_0A6038(0)) {
                func_04BD18(h);
                S32(h, 0x96C) = 0;
                S16(h, 0x102) = 0;
                S32(h, 0x36C) = 0;
                func_07CB58(PTR(h, 0x59C), 0, F32(h, 0x96C));
                func_04C1D0(h);
            }
        }
        break;
    case 46: {
        float t;
        func_041EC0(h);
        t = F32(PTR(h, 0x59C), 0x70) + 0.01666666716f;
        F32(PTR(h, 0x59C), 0x70) = t;
        if (2.0f <= t) {
            func_0A6000(0, 0xFF000000, 0x20, 0x20, 3, 0);
            if (func_0A6038(0)) {
                func_001088(0, (int)D_00003008, 0);
                func_04BD18(h);
                S32(h, 0x96C) = 0;
                S16(h, 0x102) = 0;
                S32(h, 0x36C) = 0;
                func_07CB58(PTR(h, 0x59C), 0, F32(h, 0x96C));
                func_04C1D0(h);
            }
        }
        F32(h, 0x34) -= 0.01666666716f;
    } break;
    case 49:
        if (U32(PTR(h, 0x59C), 0x64) & 0x200000) {
            S16(h, 0x100) = -1;
            S16(h, 0x102) = 0x2A;
            U32(PTR(h, 0x59C), 0x64) &= ~0x200000;
            func_03F198(h);
        }
        return;
    case 59:
        {
            float out;
            float arr[3];
            float lo;
            float hi;
            float c;
            float len2;
            float len;
            float inv;
            float *p;
            float *q;
            float *px;
            float *pv;
            float *e;
            float *s3;
            float *src;
            float k1;
            float k2;
            float lim;
            float *g;
            float f1;
            float base;
            float rng;
            float d;
            int two;
            int t;
            int n;
            int one;

            one = 1;
            base = D_001F4744;
            rng = D_001F4748 - base;
            F32(h, 0x2E0) = base + rng * ((float)rand() * 4.656612873077393e-10f);
            {
                int pa = (int)(h + 0x30);
                arr[0] = F32(pa, 0);
                arr[1] = F32(pa, 4);
                arr[2] = F32(pa, 8);
                arr[1] = arr[1] + 1.0f;
            }
            if (func_020CE0((int)&out, (int)buf, (int)arr, (int)D_00217E88, 0x200, 1, 0, 100.0f))
            {
                if (U16(h, 0x108) == 0)
                {
                    if (out <= 3.3f)
                    {
                        U16(h, 0x108) = one;
                        U16(h, 0x10A) = one;
                        break;
                    }
                }
                else if (U16(h, 0x108) == one)
                {
                    if (3.5f <= out)
                    {
                        U16(h, 0x108) = 0;
                        U16(h, 0x10A) = 0;
                        break;
                    }
                    F32(h, 0x2E0) = -F32(h, 0x2E0);
                }
            }
            t = (int)(D_001EF29C * 59.99880218505859375f);
            two = 2;
            n = c59_Min(&t, &two);
            f1 = F32(h, 0x2E0);
            px = (float *)(h + 0x2DC);
            pv = (float *)(h + 0x2E4);
            k1 = 0.02f;
            k2 = 0.2f;
            lim = 1000.0f;
            s3 = (float *)(h + 0x304);
            if (n > 0)
            do
            {
                d = (f1 - *px) * k1 - *pv * k2;
                *pv = d;
                if (d > lim)
                    *pv = lim;
                else if (d < -1000.0f)
                    *pv = -1000.0f;
                *px = *px + *pv;
                n--;
            } while (n != 0);
            F32(h, 0x34) = F32(h, 0x34) + F32(h, 0x2DC);
            func_047FC8(h);
            func_048F48(h);
            if (F32(h, 0xD0) != 0.0f)
            {
                p = (float *)(h + 0x210);
                len2 = F32(h, 0x210) * F32(h, 0x210) + p[1] * p[1] + p[2] * p[2];
                p = 0;
                len = sqrtf(len2);
                inv = 1.0f / len;
                q = (float *)(h + 0x210);
                F32(h, 0x210) = inv * F32(h, 0x210);
                q[1] = inv * q[1];
                q[2] = inv * q[2];
                lo = -1.0f;
                hi = 1.0f;
                e = (float *)(h + 0x200);
                c = F32(h, 0x200) * F32(h, 0x210) + e[2] * q[2];
                c = *c59_Clamp(&c, &lo, &hi);
                c = acosf(c);
                if (D_001F474C < c)
                    c = D_001F474C;
                if (func_014810((int)(h + 0x200), (int)q))
                    c = -c;
                func_124208(s3, (float *)(h + 0x10), (float *)(h + 0x20), c);
            }
            else
            {
                F32(h, 0x304) = D_00217E88[0];
                s3[1] = D_00217E88[1];
                s3[2] = D_00217E88[2];
            }
        }
        break;
    case 60:
        {
            float *d = (float *)(h + 0x304);
            d[0] = D_00217E88[0];
            d[1] = D_00217E88[1];
            d[2] = D_00217E88[2];
            S16(h, 0x102) = 4;
        }
        break;
    case 61:
        {
            float v[3];
            int n;
            int two;
            int *p;
            int cnt;
            float z;
            float *a;
            float *b;
            float k;
            float k2;
            float lim;
            char *q;

            func_047FC8(h);
            func_0477E0(h, 0, 0);
            if (F32(h, 0x240) != 0.0f)
                S16(h, 0x102) = 2;
            q = PTR(h, 0x5A4);
            if (q != 0 && U8(q, 0x45) != 10)
            {
                S16(h, 0x102) = 0;
                func_04DA70(h, 0, 0, 1, 0.2f, 0.0f);
            }
            z = 0.0f;
            v[1] = z;
            v[0] = z;
            if (func_049C28(h, &v[0], &v[1], &v[2], h + 0x148, 0.5f, 0.75f) == 1)
            {
                S16(h, 0x102) = 2;
                break;
            }
            F32(h, 0x2E0) = v[0];
            a = (float *)(h + 0x2DC);
            k = F32(h, 0x2E8);
            k2 = F32(h, 0x2EC);
            lim = F32(h, 0x2F0);
            n = (int)(D_001EF29C * 59.998802185058594f);
            two = 2;
            p = (n >= 2) ? &two : &n;
            cnt = *p;
            b = (float *)(h + 0x2E4);
            if (cnt > 0)
                do
                {
                    float t = (v[0] - *a) * k - *b * k2;
                    *b = t;
                    if (lim < t)
                        *b = lim;
                    else if (t < -lim)
                        *b = -lim;
                    *a += *b;
                    cnt--;
                } while (cnt != 0);
            F32(h, 0x34) = F32(h, 0x2DC);
        }
        break;
    case 63:
        {
            float z;
            float *p;
            float *v;
            float *w;
            float *d;
            float len2;
            float len;
            float inv;
            float d0;

            z = 0.0f;
            func_04A490(h, F32(h, 0x120) + F32(h, 0x138));
            func_04A4C0(h);
            p = (float *)(h + 0x30);
            v = (float *)(h + 0x1B4);
            F32(h, 0x30) = F32(h, 0x30) + F32(h, 0x1B4);
            p[1] = p[1] + v[1];
            p[2] = p[2] + v[2];
            w = v;
            v++;
            if (*v < z)
            {
                if (func_07CE40((char *)S32(h, 0x59C)) != 5)
                    func_04DA70(h, 5, 0, 1, 0.125f, z);
            }
            if (func_04AD00(h) != 0)
                F32(h, 0x120) = -0.012000002f;
            d0 = F32(h, 0xD0);
            F32(h, 0x26C) = d0;
            if (d0 < 0.3f)
            {
                F32(h, 0x210) = F32(h, 0x1B4);
                d = (float *)(h + 0x210);
                d[2] = w[2];
                S32(h, 0x214) = 0;
                c63_Norm(h, d);
                F32(h, 0x26C) = 1.0f;
            }
            else
            {
                F32(h, 0x210) = F32(h, 0xC0);
                d = (float *)(h + 0x210);
                d[2] = F32(h, 0xC8);
                S32(h, 0x214) = 0;
                len2 = F32(h, 0x210) * F32(h, 0x210) + d[1] * d[1] + d[2] * d[2];
                if (!(len2 < 2.3841858e-07f))
                {
                    len = sqrtf(len2);
                    inv = 1.0f / len;
                    F32(h, 0x210) = F32(h, 0x210) * inv;
                    d[1] = d[1] * inv;
                    d[2] = d[2] * inv;
                }
            }
            func_048948(h);
        }
        break;
    case 66:
        func_041988(h, 1);
        if (0.66666669f <= func_07CA90(S32(h, 0x59C)))
            S16(h, 0x102) = 0;
        break;
    case 68:
        func_04D6D8(h);
        break;
    case 70:
        func_04D7D8(h);
        break;
    case 50:
        {
            float k;
            float v;

            k = func_07CA90(S32(h, 0x5B0));
            k = k / func_07CA60(S32(h, 0x5B0));
            v = (F32(h, 0x2E0) - F32(h, 0x2DC)) * k + F32(h, 0x2DC);
            F32(h, 0xAD8) = F32(h, 0xAD8) + 1.0f;
            F32(h, 0x34) = v;
            if (60.000004f <= F32(h, 0xAD8))
            {
                S16(h, 0x100) = 0x2F;
                F32(h, 0xAD8) = 10.0002003f;
            }
        }
        break;
    case 73:
        {
            float a, r, x, t, ab, s, v, g;
            int ne;
            if (D_00234FF4 == 0) {
                D_00234FF4 = 1;
                D_00234FF0 = D_001F4764;
            }
            a = F32(h, 0x16C);
            r = a / F32(h, 0x170);
            if (D_001F4768 < r) {
                if (D_001F4774 < r) {
                    F32(h, 0x16C) = a + D_001F4778 * 0.0333333351f;
                    D_00234FF0 = D_001F477C;
                } else {
                    F32(h, 0x16C) = a + D_001F476C * 0.0333333351f;
                    D_00234FF0 = D_001F4770;
                }
            } else {
                F32(h, 0x16C) = a + D_001F4760 * 0.0333333351f;
                D_00234FF0 = D_001F4764;
            }
            x = D_001F475C * (r + r - 1.0f);
            t = tanf(x);
            ab = __builtin_fabsf(t);
            s = sqrtf(ab);
            v = (ab + ab) * s + -1.0f;
            g = D_001F4758 * v * D_00234FF0;
            F32(h, 0x1B8) = g;
            if (g < -0.379999995f) {
                F32(h, 0x1B8) = -0.379999995f;
            }
            if (F32(h, 0x16C) >= F32(h, 0x170)) {
                ne = (S32(h, 0x168) != 2);
                if (ne) {
                    F32(h, 0x140) = 12.0002403f;
                }
                S32(h, 0x168) = 2;
            }
            if (S32(h, 0x168) == 2) {
                U64(h, 0x960) |= 0x4000000000ULL;
            }
            func_047FC8(h);
            func_048F48(h);
            func_04AA58(h);
            if (func_04AD00(h)) break;
            func_04A620(h);
            if (func_07CAB8(PTR(h, 0x59C), 0)) {
                S16(h, 0x102) = 4;
            }
        }
        break;
    case 75:
        {
            float x;

            func_087DE8(0x4000);
            if (S32(h, 0x36C) == 0x5E) {
                if (func_07CAB8(PTR(h, 0x59C), 0)) {
                    S16(h, 0x102) = 0x4C;
                    break;
                }
                x = func_07CA90(PTR(h, 0x59C));
                if (0.733333349f < x && S32(h, 0x59C) != 0 && S32(h, 0xDA4) == 0) {
                    float *P = (float *)(h + 0x30);
                    float *Q = (float *)(h + 0xDC8);
                    float *R = (float *)(h + 0x10);
                    float *D1 = (float *)(h + 0xD98);
                    float *S = (float *)(h + 0x20);
                    float *D2 = (float *)(h + 0xDA8);
                    float *D3 = (float *)(h + 0xDB8);

                    F32(h, 0xDC8) = F32(h, 0x30);
                    Q[1] = P[1];
                    Q[2] = P[2];
                    F32(h, 0xD98) = F32(h, 0xDC8) + F32(h, 0x10) * 0.5f;
                    D1[1] = Q[1] + R[1] * 0.5f;
                    D1[2] = Q[2] + R[2] * 0.5f;
                    c75_Madd(D2, Q, S, 1.0f);
                    F32(h, 0xDA8) = F32(h, 0xDA8) + F32(h, 0x10) * 0.5f;
                    D2[1] = D2[1] + R[1] * 0.5f;
                    D2[2] = D2[2] + R[2] * 0.5f;
                    F32(h, 0xDB8) = D_0020E3E0[0];
                    D3[1] = D_0020E3E0[1];
                    D3[2] = D_0020E3E0[2];
                    S32(h, 0xDA4) = func_1AE608((int)D2, (int)D1, (int)D3);
                    func_078DB8(S32(h, 0x59C), (int)D_0020F6C8, 0);
                    break;
                }
                if (!(0.800000012f < x)) break;
                if (S32(h, 0xDA4) == 0) break;
                if (!(x < 1.05666673f)) break;
                {
                    float t, k0, k1;
                    float *pk, *pa, *pb, *pc, *pd, *pe;

                    t = (1.06666672f - x) / 0.26666671f;
                    pc = (float *)(h + 0x10);
                    pa = (float *)(h + 0xDC8);
                    pb = (float *)(h + 0xD98);
                    pe = (float *)(h + 0x20);
                    pd = (float *)(h + 0xDA8);
                    pk = D_0020E3E0;
                    k0 = pk[0];
                    k1 = pk[1];
                    F32(h, 0xDC4) = t;
                    c75_Madd(pb, pa, pc, t * 0.5f);
                    c75_Madd(pd, pa, pe, F32(h, 0xDC4));
                    c75_Madd(pd, pd, pc, F32(h, 0xDC4) * 0.5f);
                    F32(h, 0xDB8) = k0 * F32(h, 0xDC4);
                    F32(h, 0xDBC) = k1 * F32(h, 0xDC4);
                    F32(h, 0xDC0) = pk[2] * F32(h, 0xDC4);
                }
            } else {
                func_04DAA0(h, 0x5E, 0.0f);
            }
        }
        break;
    case 76: {
        float *v, *pd, *pa, *pb, *pc, *pq;
        float z, t, u, s, w;

        func_087DE8(0x4000);
        t = F32(h, 0xD94);
        pa = (float *)(h + 0xDC8);
        pb = (float *)(h + 0xD88);
        u = 1.0f - t;
        v = (float *)(h + 0xD98);
        pc = (float *)(h + 0x20);
        pd = (float *)(h + 0xDA8);
        pq = (float *)(h + 0x10);
        c76_Lerp(v, pa, pb, u, t);
        z = 0.0f;
        s = F32(h, 0xD94) * F32(h, 0xD94) * z * F32(h, 0xD94) + F32(h, 0xD94) * F32(h, 0xD94) * -1.0f + F32(h, 0xD94) * 2.0f + z;
        F32(h, 0xD9C) = F32(h, 0xDCC) + (F32(h, 0xD8C) - F32(h, 0xDCC)) * s;
        c76_Madd(pd, v, pc, F32(h, 0xDC4));
        c76_Madd(pd, pd, pq, F32(h, 0xDC4) * 0.5f);
        F32(h, 0xD94) = F32(h, 0xD94) + 0.08f;
        if (F32(h, 0xD94) > 1.0f)
            F32(h, 0xD94) = 1.0f;
        return;
    }
    case 77: {
        float t, u, w, s, v, k0, k1, k2;
        float *pd, *pe, *pa, *pb, *pc, *pk;

        func_087DE8(0x4000);
        if (S32(h, 0x59C) != 0 && S32(h, 0xDA4) == 0) {
            pa = (float *)(h + 0xDC8);
            pb = (float *)(h + 0xD98);
            pc = (float *)(h + 0x10);
            pd = (float *)(h + 0xDA8);
            pe = (float *)(h + 0x20);
            c77_Copy3(pa, (float *)(h + 0x30));
            c77_Madd(pb, pa, pc, 0.5f);
            c77_Madd(pd, pa, pe, 1.0f);
            c77_Madd(pd, pd, pc, 0.5f);
            F32(h, 0xDC4) = 0.1f;
            pk = D_0020E3E0;
            k0 = pk[0];
            k1 = pk[1];
            k2 = pk[2];
            F32(h, 0xDB8) = k0 * F32(h, 0xDC4);
            F32(h, 0xDC0) = k2 * F32(h, 0xDC4);
            F32(h, 0xDBC) = k1 * F32(h, 0xDC4);
            S32(h, 0xDA4) = func_1AE608((int)(h + 0xDA8), (int)(h + 0xD98), (int)(h + 0xDB8));
            func_078DB8(S32(h, 0x59C), (int)D_0020F6C8, 0);
            return;
        }
        {
            t = F32(h, 0xD94);
            if (1.0f < t) {
                S16(h, 0x102) = 0x4E;
                return;
            }
            if (S32(h, 0xDA4) == 0)
                return;
            w = 1.0f - t;
            c77_Lerp((float *)(h + 0xD98), (float *)(h + 0xD88), (float *)(h + 0xDC8), w, t);
            u = 1.0f - F32(h, 0xD94);
            if (u <= 0.0001f) {
                v = F32(h, 0xDCC);
            } else if (0.999f <= u) {
                v = F32(h, 0xD8C);
            } else {
                s = u * u * -2.0f * u + u * u * 3.0f;
                v = (F32(h, 0xD8C) - F32(h, 0xDCC)) * s + F32(h, 0xDCC);
            }
            F32(h, 0xD9C) = v;
            F32(h, 0xD94) = F32(h, 0xD94) + 0.08f;
            return;
        }
    }
    case 78: {
        float x, t, k0, k1;
        float *pk, *pa, *pb, *pc, *pd, *pe;

        if (func_07CAB8(PTR(h, 0x59C), 0)) {
            func_087DE8(2);
            func_04DBB8(h);
            break;
        }
        x = func_07CA90(S32(h, 0x59C));
        if (1.3666667f < x) {
            func_04DB68(h);
        } else if (0.43333334f <= x && x <= 1.0f) {
            t = (x - 0.43333334f) / 0.56666666f;
            pc = (float *)(h + 0x10);
            pa = (float *)(h + 0xDC8);
            pb = (float *)(h + 0xD98);
            pe = (float *)(h + 0x20);
            pd = (float *)(h + 0xDA8);
            pk = D_0020E3E0;
            k0 = pk[0];
            k1 = pk[1];
            F32(h, 0xDC4) = t;
            c78_Madd(pb, pa, pc, t * 0.5f);
            c78_Madd(pd, pa, pe, F32(h, 0xDC4));
            c78_Madd(pd, pd, pc, F32(h, 0xDC4) * 0.5f);
            F32(h, 0xDB8) = k0 * F32(h, 0xDC4);
            F32(h, 0xDBC) = k1 * F32(h, 0xDC4);
            F32(h, 0xDC0) = pk[2] * F32(h, 0xDC4);
        }
        func_087DE8(0x4000);
        break;
    }
    case 67:
        return;
    }
    func_049F48(h);
}
