extern void func_09FB90(short, short, short, short, unsigned int, unsigned int);

void func_0A6C80(short x, short y, short right, short bottom, unsigned int color)
{
    int width = right - x;
    int height;

    if (width >= 0x1E1 || (height = bottom - y) >= 0x111) {
        func_09FB90(x, y, (short)width, (short)(bottom - y), color,
                    0xFFFFFF);
        return;
    }
    func_09FB90(x, y, (short)width, (short)height, color, 0xFFFFFF);
}
