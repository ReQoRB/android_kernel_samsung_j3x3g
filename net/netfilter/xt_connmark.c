#include <linux/module.h>
#include <linux/skbuff.h>
#include <net/netfilter/nf_conntrack.h>
#include <linux/netfilter/x_tables.h>
#include <linux/netfilter/xt_connmark.h>

MODULE_LICENSE("GPL");
MODULE_ALIAS("ipt_connmark");
MODULE_ALIAS("ip6t_connmark");

static bool connmark_mt(const struct sk_buff *skb, struct xt_action_param *par)
{
	const struct xt_connmark_mtinfo1 *info = par->matchinfo;
	enum ip_conntrack_info ctinfo;
	const struct nf_conn *ct = nf_ct_get(skb, &ctinfo);
	if (ct == NULL)
		return false;
	return ((ct->mark & info->mask) == info->mark) ^ info->invert;
}

static struct xt_match connmark_mt_reg __read_mostly = {
	.name = "connmark", .revision = 1, .family = NFPROTO_UNSPEC,
	.match = connmark_mt, .matchsize = sizeof(struct xt_connmark_mtinfo1),
	.me = THIS_MODULE,
};

static int __init connmark_mt_init(void) { return xt_register_match(&connmark_mt_reg); }
static void __exit connmark_mt_exit(void) { xt_unregister_match(&connmark_mt_reg); }
module_init(connmark_mt_init);
module_exit(connmark_mt_exit);
