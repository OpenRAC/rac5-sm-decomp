struct DepthRangeFields {
    char pad_00[0x20D4];
    unsigned short first;
    unsigned short second;
};

extern struct DepthRangeFields D_002B3DC0;

void func_0A72C8(unsigned short first, unsigned short second)
{
    struct DepthRangeFields *pair = &D_002B3DC0;
    pair->first = first;
    pair->second = second;
}
