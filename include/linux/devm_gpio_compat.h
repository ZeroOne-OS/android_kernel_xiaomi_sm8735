/* SPDX-License-Identifier: GPL-2.0-only */
/* devm_gpio_request() for the drivers which still use GPIO numbers */
#ifndef _LINUX_DEVM_GPIO_COMPAT_H
#define _LINUX_DEVM_GPIO_COMPAT_H

#include <linux/device.h>
#include <linux/gpio.h>

/* The table entry of gpio_request_array(), still used by the camera driver */
struct gpio {
	unsigned int gpio;
	unsigned long flags;
	const char *label;
};

static inline void devm_gpio_compat_free(void *gpio)
{
	gpio_free((unsigned long)gpio);
}

static inline int devm_gpio_request(struct device *dev, unsigned int gpio,
				    const char *label)
{
	int ret = gpio_request(gpio, label);

	if (ret)
		return ret;

	return devm_add_action_or_reset(dev, devm_gpio_compat_free,
					(void *)(unsigned long)gpio);
}

#endif
