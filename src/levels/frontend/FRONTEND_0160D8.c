extern int func_0207D0(int x);
extern int func_0212B0(int x);
extern int *func_0212D0(int x);
extern void func_021948(int x, int y);

void func_0160D8(void)
{
    unsigned int i;
    int *p;
    int w;
    int v;

    if (func_0207D0(0)) {
        for (i = 0; i < 4; i++) {
            if (func_0212B0(i) == 1) {
                p = func_0212D0(i);
                if (p != 0) {
                    v = p[3];
                    switch (v) { case 0xF: w = 0xB; break;
                    case 0x15: w = 0xC; break;
                    case 0x16: w = 3; break;
                    case 0x17: w = 0xD; break;
                    case 0x18: w = 0xE; break; default: w = p[3]; break; }
                    func_021948(i, w);
                }
            }
        }
    }
}
