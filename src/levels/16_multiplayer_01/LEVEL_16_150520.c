struct Q16 {
    void *first;
    int flag;
};

struct P16 {
    char pad0[0x45];
    unsigned char b45;
    char pad1[0x58 - 0x46];
    struct Q16 *q;
    char pad2[0x64 - 0x5C];
    unsigned int flags;
    char pad3[0x70 - 0x68];
    int z70;
};

extern char D_001D3F98[];
extern char D_001D3FA8[];

void func_038200(void *p);
void func_1172E0(void *p);
void func_1502D8(struct P16 *p, int a, int b);
void func_0A7F48(int i, char *file, int line);

void func_150520(struct P16 *p)
{
    struct Q16 *q;
    void *s0;
    int i;

    q = p->q;
    s0 = q->first;
    if (s0 != 0) {
        func_038200(s0);
        q->first = 0;
        func_1172E0(s0);
    }
    p->z70 = 0;
    p->b45 = 2;
    p->flags = p->flags | 0x20;
    func_1502D8(p, 0, 0);
    for (i = 0; i < 2; i++) {
        if (q->flag != 0) {
            do { func_0A7F48(i, D_001D3F98, 0x697); } while (0);
        } else {
            func_0A7F48(i, D_001D3FA8, 0x698);
        }
    }
}
