/* Read the selected bits of one byte in the record flag table. */
extern char *D_00027E9C;

int func_0032C0(int offset, unsigned char mask)
{
    const unsigned char *entry = (const unsigned char *)D_00027E9C + offset;
    return entry[0x8C0] & mask;
}
