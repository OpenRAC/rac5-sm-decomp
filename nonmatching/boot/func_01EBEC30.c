/*
 * USA boot 0x01EBEC30. The pinned compiler and assembler at -O2 -G0
 * link 52 bytes with three differing words beginning at +0x14.
 * Reopen with evidence for the converted byte's register lifetime or the
 * unconditional back-edge load before changing the loop again.
 */
void func_01EBEC30(char *path)
{
    goto test;

next:
    {
        unsigned char c = *path;
        if ((unsigned int)(c - 'a') < 26)
            *path = c - ('a' - 'A');
        ++path;
    }
test:
    if (*path)
        goto next;
}
