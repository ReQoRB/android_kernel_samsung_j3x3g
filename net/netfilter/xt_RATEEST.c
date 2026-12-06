#include <linux/module.h>
MODULE_LICENSE("GPL");
static int __init xt_RATEEST_c_init(void) { return 0; }
static void __exit xt_RATEEST_c_exit(void) {}
module_init(xt_RATEEST_c_init);
module_exit(xt_RATEEST_c_exit);
