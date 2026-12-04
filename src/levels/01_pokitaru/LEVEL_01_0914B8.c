/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_0028A180;

void func_0914B8(int initialize, int priority)
{
    if (priority == 0xFFFF) {
        if (initialize != 0) {
            D_0028A180.f_00 = 0;
            D_0028A180.f_04 = 0;
            D_0028A180.f_08 = 0;
            D_0028A180.f_0C = 1.0f;
        }
    }
}
