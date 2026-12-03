/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_0033EBB0;

void func_0C6550(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_0033EBB0.a = 0;
        D_0033EBB0.d = 1.0f;
        D_0033EBB0.c = 0;
        D_0033EBB0.b = 0;
    }
}
