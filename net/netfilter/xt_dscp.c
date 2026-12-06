#include <linux/module.h>
MODULE_LICENSE("GPL");
static int __init xt_dscp_c_init(void) { return 0; }
static void __exit xt_dscp_c_exit(void) {}
module_init(xt_dscp_c_init);
module_exit(xt_dscp_c_exit);
