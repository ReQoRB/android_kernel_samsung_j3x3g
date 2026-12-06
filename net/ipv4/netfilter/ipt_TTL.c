#include <linux/module.h>
MODULE_LICENSE("GPL");
static int __init ipt_TTL_c_init(void) { return 0; }
static void __exit ipt_TTL_c_exit(void) {}
module_init(ipt_TTL_c_init);
module_exit(ipt_TTL_c_exit);
