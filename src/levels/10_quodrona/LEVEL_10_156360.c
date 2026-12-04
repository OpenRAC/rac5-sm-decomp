/* LEVEL_10:0x156360 -- placement copy of LEVEL_06_14DF10.c: returns one of four codes from two byte flags after two helper calls. */
struct Inner10 {
    char pad0[0x30];
    void *f30;
    char pad1[0x3C - 0x34];
    unsigned char b3C;
    unsigned char b3D;
};

struct Outer10 {
    char pad0[0x54];
    struct Inner10 *p54;
};

void func_019938(int *p);
struct TriggerVolume;
extern int func_084D08(const struct TriggerVolume *volume, const float *point);

int func_156360(struct Outer10 *a0)
{
    struct Inner10 *s0;
    int tmp;

    s0 = a0->p54;
    func_019938(&tmp);
    if (func_084D08((const struct TriggerVolume *)s0->f30, (const float *)(&tmp)) == 0) {
        return s0->b3D == 0 ? 3 : 4;
    }
    return s0->b3C == 0 ? 6 : 7;
}
