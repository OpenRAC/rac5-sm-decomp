/* USA LEVEL_16.REL 0x11C3E0, 780 bytes.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 680/780 bytes, 152 differing words, first at +0x48.
 * Reopen after resolving alpha representation and the original rectangle tint expression.
 */

extern int D_0019AEA0;
extern int D_001B8538, D_001B853C, D_001B8540, D_001B8544;
extern unsigned char D_001B8548[];

extern void func_097540(int viewport, void *viewport_data);
extern int func_096E28(int *rect);
extern unsigned int func_196D18(float value);
extern void func_09ABA0(short left, short top, short right, short bottom,
                        unsigned int color);
extern void func_09AC30(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int top_left, unsigned int top_right,
                        unsigned int bottom_left, unsigned int bottom_right);
extern void func_09BBC8(int index, short x, short y, unsigned short width,
                        unsigned short height, int color);
extern unsigned int D_001B8528[];
extern float D_002E1420[], D_002E1428[];

void func_11C3E0(void)
{
    int rect[4];
    int viewport = D_0019AEA0;

    if (D_001B8528[viewport]) {
        unsigned int background;
        unsigned int color;
        float height;
        float ratio;
        float zero_component;
        float full_component;
        int offset;

        func_097540(viewport, 0);
        rect[0] = D_001B8538;
        rect[2] = D_001B853C;
        rect[1] = D_001B8540;
        rect[3] = D_001B8544;
        func_09ABA0((short)(rect[0] - 2), (short)(rect[1] - 2),
                    (short)(rect[2] + 2), (short)(rect[3] + 2),
                    D_001B8528[viewport] << 24);
        background = (((D_001B8528[viewport] & 0xFF) + 1) >> 1) << 24;
        background |= 0x09A5D0;
        func_09ABA0((short)rect[0], (short)rect[1], (short)rect[2],
                    (short)rect[3], background);

        height = func_096E28(rect) - 4;
        ratio = D_002E1420[viewport] / D_002E1428[viewport];
        zero_component = ratio * 0.0f;
        height *= ratio;
        full_component = zero_component + 255.0f;
        color = func_196D18(full_component) << 24;
        color |= func_196D18(zero_component + 0.0f) << 16;
        color |= func_196D18(ratio * -255.0f + 255.0f) << 8;
        color |= func_196D18(full_component);
        offset = (int)height + 2;
        func_09AC30(1.0f, 1.0f, 0.0f, (short)(rect[0] + 1),
                    (short)(rect[3] - offset), (short)(rect[2] - 1),
                    (short)(rect[3] - 2), color, color, 0xFF00FFFF, 0xFF00FFFF);
        if (D_001B8548[viewport]) {
            func_09BBC8(0x40, (short)(rect[0] + 10), (short)(rect[3] - offset),
                        32, 32, -1);
        }
    }
}
