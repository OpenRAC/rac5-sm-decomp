/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_00240980;

void func_082058(int initialize, int priority)
{
    if (priority == 0xFFFF) {
        if (initialize != 0) {
            D_00240980.f_00 = 0;
            D_00240980.f_04 = 0;
            D_00240980.f_08 = 0;
            D_00240980.f_0C = 1.0f;
        }
    }
}
