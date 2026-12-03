/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_002F5170;

void func_0BDDB8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_002F5170.a = 0;
        D_002F5170.d = 1.0f;
        D_002F5170.c = 0;
        D_002F5170.b = 0;
    }
}
