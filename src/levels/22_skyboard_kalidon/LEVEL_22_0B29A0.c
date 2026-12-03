/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_0027EE70;

void func_0B29A0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_0027EE70.a = 0;
        D_0027EE70.d = 1.0f;
        D_0027EE70.c = 0;
        D_0027EE70.b = 0;
    }
}
