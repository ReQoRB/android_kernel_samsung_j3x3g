#include <linux/module.h>
#include <linux/skbuff.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <net/tcp.h>
#include <linux/netfilter/x_tables.h>
#include <linux/netfilter/xt_tcpudp.h>
#include <linux/netfilter/xt_tcpmss.h>

MODULE_LICENSE("GPL");
MODULE_ALIAS("ipt_TCPMSS");
MODULE_ALIAS("ip6t_TCPMSS");

static unsigned int tcpmss_tg4(struct sk_buff *skb, const struct xt_action_param *par)
{
	const struct xt_tcpmss_info *info = par->targinfo;
	struct iphdr *iph;
	struct tcphdr *tcph;
	u16 newmss;
	u8 *opt;
	unsigned int i, optlen, tcphoff;

	if (!skb_make_writable(skb, skb->len))
		return NF_DROP;
	iph = ip_hdr(skb);
	tcphoff = iph->ihl * 4;
	if (skb->len < tcphoff + sizeof(struct tcphdr))
		return NF_DROP;
	tcph = (struct tcphdr *)(skb_network_header(skb) + tcphoff);
	if (!tcph->syn)
		return XT_CONTINUE;
	if (info->mss == XT_TCPMSS_CLAMP_PMTU) {
		struct dst_entry *dst = skb_dst(skb);
		if (!dst || dst_mtu(dst) <= tcphoff + sizeof(struct tcphdr))
			return XT_CONTINUE;
		newmss = dst_mtu(dst) - tcphoff - sizeof(struct tcphdr);
	} else {
		newmss = info->mss;
	}
	opt = (u8 *)tcph;
	optlen = tcph->doff * 4;
	for (i = sizeof(struct tcphdr); i + 3 < optlen; ) {
		if (opt[i] == TCPOPT_MSS && opt[i + 1] == TCPOLEN_MSS) {
			u16 oldmss = (opt[i + 2] << 8) | opt[i + 3];
			if (oldmss <= newmss)
				return XT_CONTINUE;
			opt[i + 2] = (newmss >> 8) & 0xff;
			opt[i + 3] = newmss & 0xff;
			inet_proto_csum_replace2(&tcph->check, skb, htons(oldmss), htons(newmss), false);
			return XT_CONTINUE;
		}
		i += (opt[i] < 2) ? 1 : (opt[i + 1] ? opt[i + 1] : 1);
	}
	return XT_CONTINUE;
}

static struct xt_target tcpmss_tg_reg __read_mostly = {
	.family = NFPROTO_IPV4, .name = "TCPMSS",
	.target = tcpmss_tg4, .targetsize = sizeof(struct xt_tcpmss_info),
	.proto = IPPROTO_TCP, .me = THIS_MODULE,
};

static int __init tcpmss_tg_init(void) { return xt_register_target(&tcpmss_tg_reg); }
static void __exit tcpmss_tg_exit(void) { xt_unregister_target(&tcpmss_tg_reg); }
module_init(tcpmss_tg_init);
module_exit(tcpmss_tg_exit);
