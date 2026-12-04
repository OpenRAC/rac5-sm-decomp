/* Select the Quodrona starting variant using the configured table bit. */
extern int D_00223780;
extern unsigned int func_026E08(int index, unsigned int bit);
typedef void (*MovieCompletion)(void *context);
extern void func_026088(int variant, int mode, MovieCompletion completion,
                       MovieCompletion secondary, void *context, int a5, int a6);
struct O07C670;
extern void func_07CCA0(struct O07C670 *o, int on);

void func_18E0E0(struct O07C670 *o)
{
    int id = D_00223780;

    if (id == 0x16)
        id = 3;
    else if (id == 0x17)
        id = 6;
    if (func_026E08(id * 2 + 2, 0))
        func_026088(1, 0, 0, 0, 0, -1, 1);
    else
        func_026088(0, 0, 0, 0, 0, -1, 1);
    func_07CCA0(o, 1);
}
