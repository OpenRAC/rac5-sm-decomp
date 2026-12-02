/* LEVEL_16:0x025870 -- placement copy of LEVEL_01_027B50.c: true when a status query (kind 0x1B, mask 0xFF) reports at least 5 twice and then at least 4. */
extern int func_024EA8(int offset, unsigned char mask);

int func_025870(void)
{
    if (func_024EA8(0x1B, 0xFF) >= 5u) {
        if (func_024EA8(0x1B, 0xFF) >= 5u) {
            if (func_024EA8(0x1B, 0xFF) >= 4u)
                return 1;
        }
    }
    return 0;
}
