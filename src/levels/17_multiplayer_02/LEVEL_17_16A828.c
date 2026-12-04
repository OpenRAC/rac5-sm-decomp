extern void func_06FF78(void *o, int n);
extern void func_0A7488(int i, void *prev, int id);
extern char D_001C9608[];
extern char D_001C9620[];

void func_16A828(unsigned char *obj)
{
    struct S { void *e[6]; } *p;
    unsigned char *s1;
    unsigned int i;
    int found;
    int k;

    s1 = *(unsigned char **)(obj + 0x58);
    if (obj[0x45] == 0) {
        if (s1[0x1C] == 0)
            return;
        if (s1[0x1D] == 0)
            return;
        p = *(struct S **)(obj + 0x54);
        found = 0;
        for (i = 0; i < 5; i++) {
            if (p->e[i] != 0 && (*(int *)((char *)p->e[i] + 0x64) & 1)) {
                found = 1;
                break;
            }
        }
        if (found)
            return;
        func_06FF78(p->e[5], 1);
        s1[0x1D] = 0;
        k = 0;
        do {
            if (*(int *)s1 != 0) {
                do { func_0A7488(k, D_001C9608, 0x68B); } while (0);
            } else {
                do { func_0A7488(k, D_001C9620, 0x68A); } while (0);
            }
            k++;
        } while (k < 2);
    } else if (obj[0x45] == 1) {
        func_06FF78(obj, 1);
    }
}
