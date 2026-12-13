/*
 * USA BOOT 0x01EBEC30, 52 bytes. Recovered from the retail program.
 * Test the path for termination and read the byte for the unsigned ASCII
 * range check at the same cursor, including the terminating byte.
 * Pinned -O2 -G0 -fno-schedule-insns and pinned GNU as give an exact
 * isolated SN link. Without the scheduling option two words differ,
 * starting at +0x14. Pending boundary and semantic review. No credit.
 */
void func_01EBEC30(char *path)
{
    unsigned char c;

    goto test;

next:
    if ((unsigned int)(c - 'a') < 26)
        *path = c - ('a' - 'A');
    ++path;

test:
    c = *path;
    if (*path)
        goto next;
}
