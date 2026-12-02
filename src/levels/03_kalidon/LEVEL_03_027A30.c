/* LEVEL_03:0x027A30 -- placement copy of LEVEL_01_027B50.c: true when a status query (kind 0x1B, mask 0xFF) reports at least 5 twice and then at least 4. */
extern int func_0272E8(int offset, unsigned char mask);

int func_027A30(void)
{
    if (func_0272E8(0x1B, 0xFF) >= 5u) {
        if (func_0272E8(0x1B, 0xFF) >= 5u) {
            if (func_0272E8(0x1B, 0xFF) >= 4u)
                return 1;
        }
    }
    return 0;
}
