/* LEVEL_16:0x0226F0 -- scans 25 slots, returns whether a flagged byte is set. */
int func_022890(unsigned int a, int b);
int func_022660(int a, void *b, int c);
extern int func_0224D0(int first, int second, unsigned int index, int fourth);
int func_0220C8(int a, int b);

int func_0226F0(void *p)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 25; i++) {
        if (func_022890(i, -1) == 0) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (func_022660(i, p, -1) != 0) {
                continue;
            }
            if (func_0224D0(i, (int)p, j, -1) != 0) {
                return ((unsigned char *)(func_0220C8(i, -1) + j))[0x4B] != 0;
            }
        }
    }
    return 0;
}
