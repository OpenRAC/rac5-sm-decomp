struct DepthRangeFields {
    char pad_00[0x20D4];
    unsigned short first;
    unsigned short second;
};

extern struct DepthRangeFields D_00288780;

void func_09EF68(unsigned short first, unsigned short second)
{
    struct DepthRangeFields *pair = &D_00288780;
    pair->first = first;
    pair->second = second;
}
