/* USA LEVEL_16.REL:0x159930, 116 bytes.
 * Pinned GNU EE toolchain with -fno-schedule-insns.
 * 116 linked bytes, 5 differing words from +0x04.
 * Keep the original index address for the maximum update. Reopen with the scheduler and temporary registers used for the two stride calculations.
 */
struct Obj {
    unsigned char pad0[0x58];
    unsigned char *p58;
};
static __inline__ unsigned int *max_ref(unsigned int *a, unsigned int *b) { return (*a < *b) ? b : a; }
void func_159930(struct Obj *o, unsigned int a1, unsigned int a2, float *a3, unsigned int t0, unsigned int t1, unsigned int t2, float f12)
{
    unsigned char *blk;
    unsigned char *e;
    float *q;
    unsigned int *cnt;
    int off;

    off = t2 * 28;
    blk = o->p58 + a1 * 236;
    cnt = (unsigned int *)(blk + 0xE4);
    e = blk + off;
    *(float *)(e + 0x10) = f12;
    *(unsigned int *)(e + 0x18) = t1;
    *(unsigned int *)e = a2;
    *(unsigned int *)(e + 0x14) = t0;
    q = (float *)(e + 4);
    q[0] = a3[0];
    q[1] = a3[1];
    q[2] = a3[2];
    *cnt = *max_ref(&t2, cnt);
}
