/* LEVEL_10:0x027430 -- placement copy of LEVEL_01_027B50.c: true when a status query (kind 0x1B, mask 0xFF) reports at least 5 twice and then at least 4. */
extern int func_026CE8(int offset, unsigned char mask);

int func_027430(void)
{
    if (func_026CE8(0x1B, 0xFF) >= 5u) {
        if (func_026CE8(0x1B, 0xFF) >= 5u) {
            if (func_026CE8(0x1B, 0xFF) >= 4u)
                return 1;
        }
    }
    return 0;
}
