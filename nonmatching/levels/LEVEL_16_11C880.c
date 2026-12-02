/* USA LEVEL_16.REL 0x11C880, 1052 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 924/1052 bytes, 248 differing words, first at +0xC.
 * Reopen with the shared tint representation and the two interpolation cursors.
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
extern int func_096D70(int *rect);
extern unsigned int D_001B854C;
extern unsigned int D_001CFD28[], D_001CFD30[];
extern float D_002E1430[], D_002E1438[];

void func_11C880(void)
{
    int rect[4];

    if (D_001B854C) {
        int viewport = D_0019AEA0;
        unsigned int background;
        float height;
        int width;
        int left;
        int i;

        func_097540(viewport, 0);
        rect[0] = D_001B8538;
        rect[2] = D_001B853C;
        rect[1] = D_001B8540;
        rect[3] = D_001B8544;
        func_09ABA0((short)(rect[0] - 2), (short)(rect[1] - 2),
                    (short)(rect[2] + 2), (short)(rect[3] + 2),
                    D_001B854C << 24);
        background = (((D_001B854C & 0xFF) + 1) >> 1) << 24;
        background |= 0x09A5D0;
        func_09ABA0((short)rect[0], (short)rect[1], (short)rect[2],
                    (short)rect[3], background);

        height = func_096E28(rect) - 4;
        width = (func_096D70(rect) - 2) / 2;
        left = rect[0];
        for (i = 0; i < 2; i++) {
            float ratio = D_002E1430[i] / D_002E1438[i];
            unsigned int base = D_001CFD30[i];
            unsigned int target = D_001CFD28[i];
            int right = left + width;
            int channel;
            int difference;
            unsigned int color;
            int offset;

            channel = base >> 24;
            difference = (int)(target >> 24) - channel;
            color = func_196D18(ratio * (float)difference + (float)channel) << 24;
            channel = (base >> 16) & 0xFF;
            difference = (int)((target >> 16) & 0xFF) - channel;
            color |= func_196D18(ratio * (float)difference + (float)channel) << 16;
            channel = (base >> 8) & 0xFF;
            difference = (int)((target >> 8) & 0xFF) - channel;
            color |= func_196D18(ratio * (float)difference + (float)channel) << 8;
            channel = base & 0xFF;
            difference = (int)(target & 0xFF) - channel;
            color |= func_196D18(ratio * (float)difference + (float)channel);

            offset = (int)(ratio * height) + 2;
            base = D_001CFD30[i];
            func_09AC30(1.0f, 1.0f, 0.0f, (short)(left + 1),
                        (short)(rect[3] - offset), (short)right,
                        (short)(rect[3] - 2), color, color, base, base);
            left = right;
        }
        if (D_001B8548[viewport]) {
            func_09BBC8(0x40, (short)(rect[0] + 10),
                        (short)(rect[3] - ((int)height + 2)), 32, 32, -1);
        }
    }
}
