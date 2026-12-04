/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_00277370;

void func_0B3280(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00277370.a = 0;
        D_00277370.d = 1.0f;
        D_00277370.c = 0;
        D_00277370.b = 0;
    }
}
