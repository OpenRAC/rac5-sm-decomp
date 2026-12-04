/* Divpad GCC and SN link: 1236 of 1244 bytes, first differing word at +0x00.
 * Retry by comparing guard placement and the signed-to-short gauge conversion.
 */

/* USA Pokitaru progress overlay, gauge and map markers. */
typedef struct {
    float x, y, z;
} Vec3;

extern unsigned char D_001FC158;
extern float D_001FC15C, D_001FC160, D_001FC168;
extern int D_001FC164, D_001FC17C;
extern unsigned int D_001FC180;
extern Vec3 D_001FC170, D_00327920[];
extern const unsigned int D_002115F0[], D_00211600[];
extern const int D_002115E0[];
extern const char D_002115B8[], D_002115C0[], D_002115C8[];
extern char D_00327810[];

extern void func_0AC4B0(short, short, short, short, unsigned int);
extern void func_0AC540(float, float, float, short, short, short, short,
                        unsigned int, unsigned int, unsigned int, unsigned int);
extern void func_0A8CA0(int);
extern void func_0AA460(float, float, float, short, short, const char *);
extern void func_0A9B58(float, float, short, short, const char *);
extern char *func_1324B0(int);
extern int func_02A3F0(unsigned int);
extern int func_0A3CF0(unsigned int);
extern int func_0A3D20(unsigned int);
extern void func_0ACF28(unsigned int, short, short, short, short,
                        unsigned short, unsigned short, unsigned short, unsigned short, unsigned int);
extern void func_0AD148(unsigned int, short, short, short, short, unsigned int);
extern void func_0B1620(unsigned int, float, float);
extern int sprintf(char *, const char *, ...);
extern unsigned int strlen(const char *);

void func_0B0F90(void)
{
    if (D_001FC17C != 0) {
        int fill;
        int whole;
        float length;
        char *label;
        unsigned int faded_alpha;
        int i;

        func_0AC4B0(458, 8, 478, 112, ((unsigned int)D_001FC17C << 24) | 0x000AEEFFu);
        func_0AC4B0(460, 10, 476, 110, ((unsigned int)D_001FC17C << 24));
        fill = (int)((D_001FC15C * 100.0f) / D_001FC168);
        if (D_001FC158 != 0)
            func_0AC4B0(460, 110 - fill, 476, 110, ((unsigned int)D_001FC17C << 24) | 0x00FF8000u);
        else
            func_0AC540(1.0f, 1.0f, 0.0f, 460, 110 - fill, 476, 110,
                        0xFF09A5D0u, 0xFF1C35FFu, 0xFF09A5D0u, 0xFF1C35FFu);

        func_0A8CA0(((unsigned int)D_001FC17C << 24) | 0x00FFFFFFu);
        whole = (int)D_001FC160;
        sprintf(D_00327810, D_002115B8, (int)((D_001FC160 - (float)whole) * 100.0f));
        func_0AA460(7.7999997f, 0.65f, 0.65f, 461, 126, D_00327810);
        func_0A9B58(0.65f, 0.65f, 457, 126, D_002115C0);
        sprintf(D_00327810, D_002115C8, whole);
        length = (float)strlen(D_00327810);
        func_0AA460(18.0f, 1.5f, 1.5f, 457 - (int)(length * 1.5f * 12.0f), 130, D_00327810);

        label = func_1324B0(D_002115E0[D_001FC164]);
        if (label != 0) {
            func_0A8CA0(((unsigned int)D_001FC17C << 24) | (D_002115F0[D_001FC164] & 0x00FFFFFFu));
            func_0A9B58(1.5f, 1.5f, 8, 130, label);
        }

        func_0AC4B0(2, 8, 106, 10, ((unsigned int)D_001FC17C << 24) | 0x000AEEFFu);
        func_0AC4B0(2, 10, 4, 110, ((unsigned int)D_001FC17C << 24) | 0x000AEEFFu);
        func_0AC4B0(104, 10, 106, 110, ((unsigned int)D_001FC17C << 24) | 0x000AEEFFu);
        func_0AC4B0(2, 110, 106, 112, ((unsigned int)D_001FC17C << 24) | 0x000AEEFFu);

        faded_alpha = (unsigned char)(int)((float)D_001FC17C * 0.5f);
        faded_alpha <<= 24;
        if (D_001FC180 != 0xFFFFFFFFu) {
            unsigned int color = faded_alpha | 0x00FFFFFFu;
            if (func_02A3F0(4)) {
                int width = func_0A3CF0(D_001FC180);
                int height = func_0A3D20(D_001FC180);
                func_0ACF28(D_001FC180, 4, 10, 104, 110, width, 0, 0, height, color);
            } else {
                func_0AD148(D_001FC180, 4, 10, 104, 110, color);
            }
        }

        for (i = 0; i < 3; i++)
            func_0B1620(faded_alpha | (D_00211600[i] & 0x00FFFFFFu),
                        D_00327920[i].x, D_00327920[i].z);
        func_0B1620(faded_alpha | 0x00FFFFFFu, D_001FC170.x, D_001FC170.z);
    }
}
