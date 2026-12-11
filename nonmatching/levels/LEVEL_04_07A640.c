/* USA LEVEL_04:07A640, 348-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 336
 * bytes, 57 of 87 words. No matching credit.
 * Remaining issue: blocker 09 mixed padding. Retail places one nop before the
 * first single-precision division and two before the second. The accepted
 * gnu-ee-trial-divpad route gives 352 bytes and 59 of 87 words. The same source
 * is byte-exact only on the unaccepted load-feed and load-writeback padding
 * trials, so it is a regression witness for qualifying such a rule.
 * Reopen when a padding rule for blocker 09 is qualified.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Raw12 {
    char b[12];
} Raw12;

typedef struct Desc {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
} Desc;

typedef struct Owner {
    char pad[0x30];
    float pos[3];
} Owner;

typedef struct Rec {
    Owner *owner;
    Desc *desc;
    float pos[3];
    Vec3 b;
    float c[3];
    float f2C;
    int w30;
    int w34;
    float f38;
    int w3C;
    unsigned char flag0;
    unsigned char b1;
    unsigned char b2;
} Rec;

extern int D_0020F598;
extern Rec *func_09A760(int *ok, int handle, int n);

void func_07A640(Owner *owner, Desc *desc, int b1, int flag, Vec3 *vb, float *vc)
{
    int ok = -1;
    Rec *r;
    float *s;
    float *d;

    r = func_09A760(&ok, D_0020F598, 1);
    if (r != 0) {
        r->flag0 = flag ^ 1;
        r->b1 = b1;
        r->w30 = 0;
        r->w34 = 0;
        r->b2 = flag;
        r->desc = desc;
        r->owner = owner;
        r->b = *vb;
        s = owner->pos;
        d = r->pos;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        if (flag) {
            d = r->c;
            d[0] = vc[0];
            d[1] = vc[1];
            d[2] = vc[2];
            r->f2C = 0.033333335f / desc->f4;
            r->f38 = desc->f10 * 0.5f;
        } else {
            r->f2C = 0.033333335f / desc->f8;
            r->f38 = 0.01f;
        }
    }
}
