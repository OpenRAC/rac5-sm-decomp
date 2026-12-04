/* USA LEVEL_08:0x001580. Read the current camera's float at offset 0x108. */
struct CameraView {
    unsigned char padding[0x108];
    float field108;
};

extern struct CameraView *D_00237DC8;

float func_001580(void)
{
    return D_00237DC8->field108;
}
