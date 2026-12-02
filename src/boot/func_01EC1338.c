/* Append the suffix for a supported HDD partition size. */
extern char *strcat(char *, const char *);
extern const char D_01F262B0[], D_01F262B8[], D_01F262C0[];
extern const char D_01F262C8[], D_01F262D0[], D_01F262D8[];
extern const char D_01F262E0[], D_01F262E8[], D_01F262F0[];

void func_01EC1338(char *path, unsigned int size)
{
    switch (size) {
    case 0x40000: strcat(path, D_01F262B0); break;
    case 0x80000: strcat(path, D_01F262B8); break;
    case 0x100000: strcat(path, D_01F262C0); break;
    case 0x200000: strcat(path, D_01F262C8); break;
    case 0x400000: strcat(path, D_01F262D0); break;
    case 0x800000: strcat(path, D_01F262D8); break;
    case 0x1000000: strcat(path, D_01F262E0); break;
    case 0x2000000: strcat(path, D_01F262E8); break;
    case 0x4000000: strcat(path, D_01F262F0); break;
    }
}
