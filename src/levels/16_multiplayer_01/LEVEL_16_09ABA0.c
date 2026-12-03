extern void func_094530(short, short, short, short, unsigned int, unsigned int);

void func_09ABA0(short x, short y, short right, short bottom, unsigned int color)
{
    int width = right - x;
    int height;

    if (width >= 0x1E1 || (height = bottom - y) >= 0x111) {
        func_094530(x, y, (short)width, (short)(bottom - y), color,
                    0xFFFFFF);
        return;
    }
    func_094530(x, y, (short)width, (short)height, color, 0xFFFFFF);
}
