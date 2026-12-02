/*
 * USA SCUS_976.15 boot ps2fioCopyDir at 0x01EBC878.
 * 504-byte retail body, measured with prodg2953 -O2 -G0 and the pinned GNU
 * assembler.
 * Isolated SN link produced 496 bytes with 43 differing words, first at +0x48.
 * The measured 64-bit counter stores use ProDG long. Revisit scheduling of the
 * counter clear and the two cleanup exits.
 */

typedef struct FioDevice {
    unsigned int reserved00[4];
    int (*open)(const char *, int, int);
    int (*read)(int, void *, int);
    int (*write)(int, void *, int);
    unsigned int reserved1c;
    int (*close)(int);
    unsigned int reserved24[3];
    int (*mkdir)(const char *, int);
    unsigned int reserved34[5];
    int (*dopen)(const char *);
    int (*dread)(int, void *);
    int (*dclose)(int);
} FioDevice;

typedef struct {
    int active;
    int reserved04;
    unsigned long copied;
    long total;
} CopyStatus;

extern CopyStatus D_01FD41F0;
extern const char D_01F25FD0[];
extern FioDevice *ps2fio_get_handle(const char *);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern unsigned int strlen(const char *);
extern int ps2fioMkdir(const char *, int);
extern const char *func_1EBAE98(const char *);
extern void func_1EBAF00(char *, const char *);
extern long func_1EBB118(char *, FioDevice *);
extern int func_1EBB548(char *, char *, FioDevice *, FioDevice *, void *, int);

int ps2fioCopyDir(const char *source, const char *destination, void *buffer, int size)
{
    char destination_path[1024];
    char source_path[1024];
    FioDevice *source_device, *destination_device;
    int result;

    if (size == 0 || (size & 0xfff) != 0)
        return -0x403;
    source_device = ps2fio_get_handle(source);
    if (!source_device)
        return -0x13;
    destination_device = ps2fio_get_handle(destination);
    if (!destination_device)
        return -0x13;

    if (!source_device->open || !source_device->read || !source_device->close ||
        !source_device->dopen || !source_device->dread || !source_device->dclose ||
        !destination_device->open || !destination_device->write ||
        !destination_device->close || !destination_device->mkdir)
        return -0x30;

    strcpy(source_path, source);
    strcpy(destination_path, destination);
    if (source_path[strlen(source_path) - 1] == '/') {
        strcat(source_path, D_01F25FD0);
    } else {
        func_1EBAF00(destination_path, func_1EBAE98(source_path));
        result = ps2fioMkdir(destination_path, 0x1ff);
        if (result < 0)
            return result;
    }

    D_01FD41F0.copied = 0;
    D_01FD41F0.total = func_1EBB118(source_path, source_device);
    D_01FD41F0.active = 1;
    result = func_1EBB548(source_path, destination_path, source_device,
                          destination_device, buffer, size);
    if (result >= 0) {
        D_01FD41F0.active = 0;
        return 0;
    }
    D_01FD41F0.active = 0;
    return result;
}
