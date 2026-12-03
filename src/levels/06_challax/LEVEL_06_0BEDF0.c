/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_00316030;

void func_0BEDF0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00316030.a = 0;
        D_00316030.d = 1.0f;
        D_00316030.c = 0;
        D_00316030.b = 0;
    }
}
