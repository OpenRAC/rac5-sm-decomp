extern const unsigned char D_01F20CB0[];
extern int sceOpen(const unsigned char *, int, ...);
extern int sceRead(int, void *, unsigned int);
extern int sceClose(unsigned int);
extern int atoi(const char *);

int func_01E9C530(void)
{
    char buffer[256];
    int fd = sceOpen(D_01F20CB0, 1);
    unsigned int length;
    char *cursor;

    if (fd < 0)
        return -1;

    /* The return from the one-byte read is ignored by the original. */
    length = 0;
    cursor = buffer;
    for (; length < sizeof(buffer); ++length) {
        sceRead(fd, cursor, 1);
        if (*cursor++ == '\0')
            break;
    }
    sceClose(fd);
    return atoi(buffer + (length - 9)) > 20010608;
}

/*
 * USA boot func_01E9C530, 0x01E9C530..0x01E9C5D0.
 * Returns -1 on open failure. Otherwise it uses the same descriptor for each
 * one-byte read and closes it once, before parsing at the count minus nine.
 * The original ignores read and close status. Short input can address before
 * the array and a read failure can leave an uninitialized byte.
 * The isolated SN link with sdk991111 -S -O2 -G0 and the pinned assembler
 * reproduces all 160 bytes. There is no byte difference.
 * The read-only open supplies two arguments. The original sceOpen sends the
 * incidental word left by the display caller in its request's mode field.
 * The disc's ROM driver tests the read-only flags and ignores that field.
 * The boot link needs named ROM path and sceRead bindings, with the compiled
 * definition taking the place of the absolute func_01E9C530 alias.
 */
