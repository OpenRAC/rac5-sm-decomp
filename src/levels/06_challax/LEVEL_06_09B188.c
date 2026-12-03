struct DepthRangeFields {
    char pad_00[0x20D4];
    unsigned short first;
    unsigned short second;
};

extern struct DepthRangeFields D_00289640;

void func_09B188(unsigned short first, unsigned short second)
{
    struct DepthRangeFields *pair = &D_00289640;
    pair->first = first;
    pair->second = second;
}
