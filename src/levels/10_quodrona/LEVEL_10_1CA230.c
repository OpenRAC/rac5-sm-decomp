/* Initialize the TubeController's records and resolve its shared reference. */
struct E1E2520;
struct R1E2578;

extern char D_00211F00[];
extern int D_003A1E90[];
extern int D_00232EC8[];
extern void func_1D6130(struct E1E2520 *);
extern void func_1D6188(struct R1E2578 *);
extern void func_127E68(int *, int *, int);

void func_1CA230(void *class_record)
{
    char *records = D_00211F00;

    func_1D6130((struct E1E2520 *)records);
    func_1D6188((struct R1E2578 *)records);
    func_127E68(D_003A1E90, D_00232EC8, 1);
}
