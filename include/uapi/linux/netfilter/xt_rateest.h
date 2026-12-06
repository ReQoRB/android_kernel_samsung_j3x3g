#ifndef _XT_RATEEST_H
#define _XT_RATEEST_H
#include <linux/types.h>
#include <linux/if.h>
enum xt_rateest_modes {
	XT_RATEEST_ABS,
	XT_RATEEST_REL,
	XT_RATEEST_DELTA,
	XT_RATEEST_BPS,
	XT_RATEEST_PPS,
};
struct xt_rateest_match_info {
	char name1[IFNAMSIZ];
	char name2[IFNAMSIZ];
	__u16 flags;
	__u16 mode;
	__u32 bps1;
	__u32 pps1;
	__u32 bps2;
	__u32 pps2;
	struct xt_rateest *est1 __attribute__((aligned(8)));
	struct xt_rateest *est2 __attribute__((aligned(8)));
};
struct xt_rateest_target_info {
	char name[IFNAMSIZ];
	__s8 interval;
	__u8 ewma_log;
	struct xt_rateest *est __attribute__((aligned(8)));
};
#endif /* _XT_RATEEST_H */
