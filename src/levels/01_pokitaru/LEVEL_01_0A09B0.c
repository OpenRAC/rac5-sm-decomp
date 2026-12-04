struct DepthRangeFields {
    char pad_00[0x20D4];
    unsigned short first;
    unsigned short second;
};

extern struct DepthRangeFields D_0029C8C0;

void func_0A09B0(unsigned short first, unsigned short second)
{
    struct DepthRangeFields *pair = &D_0029C8C0;
    pair->first = first;
    pair->second = second;
}
