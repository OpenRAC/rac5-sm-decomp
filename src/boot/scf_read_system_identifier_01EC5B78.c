/* Load the system identifier into the cached settings record on demand. */
extern signed char D_01EFE430[14];
extern const char D_01F266F0[];
extern int sceOpen(const char *path, int flags, ...);
extern int sceRead(int fd, void *buffer, int size);
extern int sceClose(int fd);

signed char *scf_read_system_identifier_01EC5B78(void)
{
    signed char *identifier = D_01EFE430;
    if (identifier[0] == 0) {
        int fd = sceOpen(D_01F266F0, 1);
        if (fd >= 0) {
            sceRead(fd, identifier, 14);
            sceClose(fd);
        }
    }
    return D_01EFE430;
}
