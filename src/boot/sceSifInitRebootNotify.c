/* Reset reboot notification state and clear the command buffer. */
typedef unsigned int size_t;

extern int reboot_flag_a;
extern int reboot_flag_b;
extern unsigned char reboot_block[512];
extern void *memset(void *destination, int value, size_t size);

void sceSifInitRebootNotify(void)
{
    reboot_flag_a = 0;
    reboot_flag_b = 0;
    memset(reboot_block, 0, sizeof(reboot_block));
}
