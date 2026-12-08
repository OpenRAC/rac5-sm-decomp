extern int sceCdSync(int mode);
extern int sceCdRead(int lba, int sectors, void *buffer, unsigned char *mode);
extern int sceCdGetError(void);

int func_01EBED98(int lba, int sectors, void *buffer)
{
    unsigned char mode[4];

    mode[0] = 0;
    mode[1] = 1;
    mode[2] = 0;
    do {
        sceCdSync(0);
        while (sceCdRead(lba, sectors, buffer, mode) != 1)
            ;
        sceCdSync(0);
    } while (sceCdGetError());
    return 0;
}
