/* USA LEVEL_01.REL [0x0B05F0, 0x0B0818).
 * pinned/gnu-ee-trial. Linked body 544 B, retail body 552 B.
 * 135 differing words, first difference +0x0.
 * -quiet -O2 -G0. 20 reviewed placements.
 * Review FPR save ordering and the two array initialization paths before the next
 * source-shape trial.
 */
extern int D_0031D580;
extern int D_0031D584;
extern int D_0031D588;
extern int D_0031D58C;
extern int D_001FBDD8;
extern int D_001FC130;
extern int D_001FC134;
extern float D_001FC138;
extern float D_001FC13C;
extern float D_001FC140;
extern float D_001FC144;
extern float D_001FC148;
extern unsigned char D_001FC14C;
extern unsigned char D_001FC14D;

extern void *memset(void *, int, unsigned int);
extern void func_0AD4D8(int, short, short, unsigned short, unsigned short, unsigned int);
extern void func_0AD290(int, short, short, unsigned short, float, float,
                        unsigned short, int, int, int, int, float);

void func_0B05F0(void)
{
    float motion[16];
    float angle[8];
    int index;
    unsigned int alpha;

    if (!D_0031D584) {
        D_0031D584 = 1;
        D_0031D580 = D_001FBDD8;
    }
    func_0AD4D8(D_0031D580, 100, 100, 32, 32, 0xffffffffu);
    if (!D_0031D58C) {
        D_0031D58C = 1;
        D_0031D588 = D_001FC130;
    }

    memset(motion, 0, sizeof(motion));
    motion[2] = 1.0f;
    motion[5] = 1.0f;
    motion[6] = -1.0f;
    motion[9] = -1.0f;
    memset(angle, 0, sizeof(angle));
    angle[5] = 1.0f;
    angle[6] = -1.0f;

    if (--D_0031D588 == 0) {
        D_001FC134 += 2;
        if (D_001FC134 > 15)
            D_001FC134 = 0;
        D_0031D588 = D_001FC130;
    }

    D_001FC14C += D_001FC14D;
    index = D_001FC134;
    D_001FC13C += D_001FC140 * motion[index + 1];
    D_001FC148 += D_001FC144 * angle[index >> 1];
    D_001FC138 += D_001FC140 * motion[index];

    alpha = D_001FC14C;
    func_0AD290(D_0031D580, 200, 200, 64, D_001FC138, D_001FC13C,
                64, (alpha << 24) | 0x00ffffffu, alpha | 0x80ffff00u,
                (alpha << 16) | 0xff000000u, (alpha << 8) | 0x800000ffu,
                D_001FC148);
}
