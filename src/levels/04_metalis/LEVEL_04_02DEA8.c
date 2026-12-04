/* LEVEL_04:0x02DEA8 -- placement copy of LEVEL_01_02E208.c: packs six bit fields into one flag word and passes it with a local buffer to two helpers. */

void func_099A40(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
int func_099C18(void *buf);
extern unsigned char D_0002CE68[];

int func_02DEA8(unsigned int p0, unsigned int p1, unsigned int p2, unsigned int p3, unsigned int p4, unsigned int p5)
{
    unsigned int buf[4];
    unsigned int flags;
    unsigned int t;

    flags = p0 << 27;
    flags |= p1 << 16;
    flags |= p2 << 15;
    flags |= p3 << 14;
    t = (p4 << 10) | 0x3000;
    flags |= t;
    flags |= p5 << 6;
    func_099A40(buf, flags | 0x5, (unsigned int)D_0002CE68, 0x38, 0, -1, 0);
    return func_099C18(buf);
}
