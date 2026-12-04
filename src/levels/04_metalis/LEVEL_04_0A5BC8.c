struct DepthRangeFields {
    char pad_00[0x20D4];
    unsigned short first;
    unsigned short second;
};

extern struct DepthRangeFields D_002B70C0;

void func_0A5BC8(unsigned short first, unsigned short second)
{
    struct DepthRangeFields *pair = &D_002B70C0;
    pair->first = first;
    pair->second = second;
}
