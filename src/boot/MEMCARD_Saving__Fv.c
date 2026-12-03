/* Lower the boolean result to a byte-sized aggregate. */
typedef struct {
    unsigned char value;
} bool8;

extern unsigned char memcard_region[];

int MEMCARD_Saving__Fv(void)
{
    bool8 saving;

    saving.value = 0;
    if ((unsigned char)(memcard_region[0x1A] - 11) < 7)
        saving.value = memcard_region[0x1B] == 2;
    return saving.value;
}
