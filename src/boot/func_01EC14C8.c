extern void func_01EC1338(char *size_name, unsigned int size);
extern unsigned int strlen(const char *);
extern int sceIoctl2(int fd, unsigned int command, void *input,
                     unsigned int input_size, void *output, unsigned int output_size);

int func_01EC14C8(int fd, unsigned int size)
{
    char size_name[16];

    size_name[0] = '\0';
    func_01EC1338(size_name, size);
    return sceIoctl2(fd, 0x6801, size_name, strlen(size_name) + 1, 0, 0);
}
