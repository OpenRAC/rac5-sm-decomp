/* LEVEL_02:0x028338 -- placement copy of LEVEL_01_027B50.c: true when a status query (kind 0x1B, mask 0xFF) reports at least 5 twice and then at least 4. */
extern int func_027BF0(int offset, unsigned char mask);

int func_028338(void)
{
    if (func_027BF0(0x1B, 0xFF) >= 5u) {
        if (func_027BF0(0x1B, 0xFF) >= 5u) {
            if (func_027BF0(0x1B, 0xFF) >= 4u)
                return 1;
        }
    }
    return 0;
}
