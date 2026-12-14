# SPDX-License-Identifier: GPL-2.0
aquantia-objs			+= aquantia_main.o aquantia_firmware.o aquantia_leds.o
ifdef CONFIG_HWMON
aquantia-objs			+= aquantia_hwmon.o
endif
obj-$(CONFIG_AQUANTIA_PHY)	+= aquantia.o

# Qualcomm (kernel.lnx.6.12 soc-repo)
ccflags-y += -I$(src)
aquantia-objs += ../../../../lib/crc-itu-t.o
