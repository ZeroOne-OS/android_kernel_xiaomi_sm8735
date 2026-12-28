/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Names of a fence for the log. A signaled fence can lose its ops, so ask the
 * core, which copes with that, instead of calling through fence->ops.
 */
#ifndef _LINUX_QCOM_DMA_FENCE_H
#define _LINUX_QCOM_DMA_FENCE_H

#include <linux/dma-fence.h>

static inline const char *qcom_dma_fence_driver_name(struct dma_fence *fence)
{
	const char __rcu *p;
	const char *name;

	rcu_read_lock();
	p = dma_fence_driver_name(fence);
	name = rcu_dereference(p);
	rcu_read_unlock();

	return name;
}

static inline const char *qcom_dma_fence_timeline_name(struct dma_fence *fence)
{
	const char __rcu *p;
	const char *name;

	rcu_read_lock();
	p = dma_fence_timeline_name(fence);
	name = rcu_dereference(p);
	rcu_read_unlock();

	return name;
}

/* Ask the driver of the fence without signaling it from here */
static inline bool qcom_dma_fence_ops_signaled(struct dma_fence *fence)
{
	const struct dma_fence_ops *ops;
	bool signaled;

	rcu_read_lock();
	ops = rcu_dereference(fence->ops);
	signaled = ops && ops->signaled && ops->signaled(fence);
	rcu_read_unlock();

	return signaled;
}

#endif
