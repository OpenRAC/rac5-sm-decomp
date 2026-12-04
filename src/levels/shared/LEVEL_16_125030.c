/* Refresh the first two option menu items from the current selection. */

typedef struct {
    int **base;
    unsigned int count;
} Set;

typedef struct {
    unsigned char pad[0x24];
    int alternate_second;
    float alternate_first;
} Selection;

extern Set D_001BD3F8;
extern Selection *D_001A1AB4;
extern int func_0A8990(Set *set, unsigned int index, int stride, int value, int flag);

void func_125030(void)
{
    Set *set = &D_001BD3F8;
    func_0A8990(set, 0, 1, D_001A1AB4->alternate_first == -1.0f ? 0x1E1 : 0x1E0, 0);
    func_0A8990(set, 1, 1, D_001A1AB4->alternate_second ? 0x1E7 : 0x1E8, 0);
}
