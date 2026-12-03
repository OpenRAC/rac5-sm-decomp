/* Set the default four-float value for the ENGINE_DeferredRender translation unit. */
extern float D_01F7AA00[4];

void func_1E89828(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7AA00[0] = 0.0f;
        D_01F7AA00[3] = 1.0f;
        D_01F7AA00[2] = 0.0f;
        D_01F7AA00[1] = 0.0f;
    }
}
