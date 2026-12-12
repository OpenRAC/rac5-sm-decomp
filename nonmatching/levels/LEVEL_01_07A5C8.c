/* USA LEVEL_01:07A5C8, 492-byte candidate; measured 11 December 2026.
 * Profile gnu-ee-trial-divpad, assembler r5900-mfc1; options: -mno-check-zero-division.
 * Compiled 500 bytes: 29 differing words; first difference +0x128. No matching credit.
 * Remaining issue: mixed floating-point padding (blocker 09). Retail puts two nops before
 * the inline square root and before the reciprocal of the length, but none before the
 * reciprocal of the step count, which follows its integer conversion directly. The divpad
 * route pads all three; the pinned route pads none (492 bytes, 33 differing words). The
 * reciprocal of the length also divides by the square-root result register where ours uses
 * the copied length.
 * Reopen with a qualified padding rule that separates these divisions.
 */

/* LEVEL_01:0x07A5C8 -- initialises a segment between two points from a parameter block, normalises the direction, chooses a sample count from the length and the density and emits one sample per step. */
typedef struct {
    float x;
    float y;
    float z;
} Vec;

typedef struct {
    float a;
    float b;
    int c;
    int d;
    float density;
    float e;
} Params;

typedef struct {
    char pad00[0x14];
    Vec *from;
    Vec *to;
    float a;
    float b;
    unsigned int step;
    int c;
    int d;
    float length;
    float e;
    float f;
    unsigned char done;
} Seg;

typedef struct {
    char pad00[0x14];
    Seg seg;
} Node;

typedef struct {
    float t;
} Pos;

extern float sqrtf(float);
extern void func_108D60(Node *n, void *b);
extern void func_108D80(Node *n, Pos *p, int flag);

void func_07A5C8(Node *self, void *b, float f, Vec *from, Vec *to, unsigned int count, Params *prm)
{
    Seg *s;
    Vec d;
    Pos p;
    float len;
    float dist2;
    float step;
    int n;
    int i;

    func_108D60(self, b);
    s = &self->seg;
    s->from = from;
    s->to = to;
    s->a = prm->a;
    s->b = prm->b;
    s->length = 0;
    s->e = prm->e;
    s->f = f;
    s->c = prm->c;
    s->d = prm->d;
    s->done = 0;
    s->step = 255 / count;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (dist2 < 2.3841858e-07f) {
        len = s->length;
    } else {
        float inv;
        len = sqrtf(dist2);
        inv = 1.0f / len;
        d.x *= inv;
        d.y *= inv;
        d.z *= inv;
    }
    n = (int)(len * prm->density) + 1;
    if (n <= 1)
        n = 2;
    step = 1.0f / (float)n;
    for (i = 0; i <= n; i++) {
        p.t = (float)i * step;
        func_108D80(self, &p, 0);
    }
}
