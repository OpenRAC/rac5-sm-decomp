struct DepthRangeFields {
    char pad_00[0x20D4];
    unsigned short first;
    unsigned short second;
};

extern struct DepthRangeFields D_001B4900;

void func_081318(unsigned short first, unsigned short second)
{
    struct DepthRangeFields *pair = &D_001B4900;
    pair->first = first;
    pair->second = second;
}
