#include <linux/module.h>
MODULE_LICENSE("GPL");
static int __init ip6t_HL_c_init(void) { return 0; }
static void __exit ip6t_HL_c_exit(void) {}
module_init(ip6t_HL_c_init);
module_exit(ip6t_HL_c_exit);
