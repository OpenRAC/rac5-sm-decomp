/* The original CD path passes sector, count and buffer and checks V0. Initialize all three read-mode bytes touched by sceCdRead; preserve both retry conditions. */
extern int sceCdRead(int lba, int sectors, void *buffer, unsigned char *mode);
extern int sceCdSync(int mode);
extern int sceCdGetError(void);

int func_01EC1998(int lba, int sectors, void *buffer)
{
    unsigned char mode[3];

    mode[0] = 0;
    mode[1] = 0;
    mode[2] = 0;

    do {
        while (sceCdRead(lba, sectors, buffer, mode) != 1) {
        }
        sceCdSync(0);
    } while (sceCdGetError() != 0);

    return 0;
}
