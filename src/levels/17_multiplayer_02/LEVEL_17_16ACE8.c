struct Sub {
    int first;
    char pad0[0x14 - 4];
    float f14;
    char pad1[0x1C - 0x18];
    unsigned char b1c;
    char pad2[0x1E - 0x1D];
    unsigned char b1e;
};

struct Obj {
    char pad[0x58];
    struct Sub *sub;
};

extern char D_001C9668[];
extern char D_001C9680[];
extern void func_0A7488(int index, char *previous, int id);

#define CALL_0A7488(index, previous, id) do { func_0A7488(index, previous, id); } while (0)

void func_16ACE8(struct Obj *a0)
{
    struct Sub *s1;
    int i;

    s1 = a0->sub;
    if (s1->b1e)
        return;
    if (s1->b1c == 0)
        return;
    if (s1->f14 < 41.25f) {
        for (i = 0; i < 2; i++) {
            if (s1->first != 0) {
                CALL_0A7488(i, D_001C9668, 0x68D);
            } else {
                CALL_0A7488(i, D_001C9680, 0x68C);
            }
        }
        s1->b1e = 1;
    }
}
