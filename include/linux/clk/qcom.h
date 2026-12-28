/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
 */

#ifndef __LINUX_CLK_QCOM_H
#define __LINUX_CLK_QCOM_H

#include <linux/clk-provider.h>
#include <linux/errno.h>
#include <linux/kconfig.h>
#include <linux/regmap.h>
#include <linux/types.h>

struct device;
struct platform_device;
struct regulator_bulk_data;

/**
 * struct qcom_clk_ref_desc - descriptor for a clkref_en gate clock
 * @name: clock name exposed to the common clock framework
 * @offset: clkref_en register offset from the block base
 * @regulator_names: optional supply names enabled while preparing the clock
 * @num_regulators: number of entries in @regulator_names
 */
struct qcom_clk_ref_desc {
	const char *name;
	u32 offset;
	const char * const *regulator_names;
	unsigned int num_regulators;
};

/**
 * struct qcom_clk_ref - per-clock data for a clkref_en gate clock
 * @hw: common clock framework hardware clock handle
 * @regmap: register map backing the clkref_en register
 * @desc: clock descriptor copied at registration time
 * @regulators: optional bulk regulator handles for @desc.regulator_names
 */
struct qcom_clk_ref {
	struct clk_hw hw;
	struct regmap *regmap;
	struct qcom_clk_ref_desc desc;
	struct regulator_bulk_data *regulators;
};

#if IS_ENABLED(CONFIG_COMMON_CLK_QCOM)

int qcom_clk_ref_probe(struct platform_device *pdev,
		       const struct regmap_config *config,
		       const struct qcom_clk_ref_desc * const *descs,
		       size_t num_clk_refs);

#else

static inline int
qcom_clk_ref_probe(struct platform_device *pdev,
		   const struct regmap_config *config,
		   const struct qcom_clk_ref_desc * const *descs,
		   size_t num_clk_refs)
{
	return -EOPNOTSUPP;
}

#endif

#include <linux/clk.h>
#include <linux/regulator/consumer.h>
#include <soc/qcom/crm.h>

/* Flags of the Qualcomm branch clocks for clk_set_flags() users */
enum branch_mem_flags {
	CLKFLAG_RETAIN_PERIPH,
	CLKFLAG_NORETAIN_PERIPH,
	CLKFLAG_RETAIN_MEM,
	CLKFLAG_NORETAIN_MEM,
	CLKFLAG_PERIPH_OFF_SET,
	CLKFLAG_PERIPH_OFF_CLEAR,
};

int qcom_clk_get_voltage(struct clk *clk, unsigned long rate);
int qcom_clk_set_flags(struct clk *clk, unsigned long flags);
void qcom_clk_dump(struct clk *clk, struct regulator *regulator,
		   bool calltrace);
void qcom_clk_bulk_dump(int num_clks, struct clk_bulk_data *clks,
			struct regulator *regulator, bool calltrace);
int qcom_clk_crm_set_rate(struct clk *clk,
			  enum crm_drv_type client_type, u32 client_idx,
			  u32 pwr_st, unsigned long rate);
int qcom_clk_crmb_set_rate(struct clk *clk,
			   enum crm_drv_type client_type, u32 client_idx,
			   u32 nd_idx, u32 pwr_st, u32 ab_rate, u32 ib_rate);
#endif
