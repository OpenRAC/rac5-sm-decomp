/* USA LEVEL_01:108B78, 440-byte candidate; measured 11 December 2026.
 * Profile gnu-ee-trial-divpad, assembler r5900-mfc1; options: default. Compiled
 * 444 bytes, 84 of 110 words; first difference +0xFC. No matching credit.
 * Remaining issue: blocker 09 mixed padding. Retail places two nops before the inline
 * square root and before the first reciprocal, none before the step division; the
 * divpad routes pad all three and the pinned route pads only the square root
 * (59 of 110 words). Two smaller differences: retail divides by the square-root
 * register rather than its copy, and stores the loop parameter through an integer
 * register.
 * Reopen with a public compiler route that reproduces this padding, or evidence for it.
 */

/* LEVEL_01:0x108B78 -- sets up a path between two points from a parameter block, then samples it: the number of steps follows the path length times the density (at least one) and each sample's parameter in [0, 1] is passed to the node update. */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Params {
    float f00;
    int f04;
    float density;
    float f0C;
    float f10;
} Params;

typedef struct Path {
    Vec3 *from;
    Vec3 *to;
    float f08;
    float length;
    float f10;
    float f14;
    int f18;
} Path;

typedef struct Self {
    char pad00[0x14];
    Path path;
} Self;

extern float sqrtf(float x);
extern void func_108D60(void *a, void *b);
extern void func_108D80(Self *n, float *p, int flag);

void func_108B78(Self *self, void *b, Vec3 *from, Vec3 *to, Params *p)
{
    Path *path;
    Vec3 d;
    float len2;
    float len;
    float step;
    int n;
    int i;

    func_108D60(self, b);
    path = &self->path;
    path->from = from;
    path->to = to;
    path->f18 = p->f04;
    path->f08 = p->f00;
    path->length = 0.0f;
    path->f10 = p->f0C;
    path->f14 = p->f10;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    len2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (len2 < 2.3841858e-7f) {
        len = path->length;
    } else {
        float inv;

        len = sqrtf(len2);
        inv = 1.0f / len;
        d.x *= inv;
        d.y *= inv;
        d.z *= inv;
    }
    n = (int)(len * p->density) + 1;
    if (n <= 0)
        n = 1;
    step = 1.0f / n;
    for (i = 0; i <= n; i++) {
        float t = i * step;
        func_108D80(self, &t, 0);
    }
}
