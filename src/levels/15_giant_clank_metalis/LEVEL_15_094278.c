extern void func_094038(unsigned int mode, void *first, void *second, void *third);

void func_094278(char *message, int code, unsigned int duration)
{
    func_094038(0, (void *)message, (void *)(long)code, (void *)(unsigned long)duration);
}
