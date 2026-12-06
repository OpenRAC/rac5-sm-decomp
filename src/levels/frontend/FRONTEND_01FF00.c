/* Maps a code (and a flag) to a table entry or a fixed value and passes it to func_01F778. */
extern int D_000327B0[];
extern int D_000327E0[];
extern char *func_01F778(int a);

char *func_01FF00(unsigned int c, int f)
{
    int arg;
    if (c == 0)
        return 0;
    if (c == 0x18)
        c = 0xB;
    if (f) {
        switch (c) {
        case 15: c = 4; break;
        case 21: c = 7; break;
        case 22: c = 3; break;
        case 23: arg = 0xCC; goto call;
        case 24: arg = 0xD1; goto call;
        }
    }
    if (c >= 12)
        return 0;
    if (f == 0)
        arg = D_000327B0[c];
    else
        arg = D_000327E0[c];
call:
    return func_01F778(arg);
}
