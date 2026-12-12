KDIR ?= $(HOME)/arm-workspace/linux-stable
ARCH ?= arm
CROSS_COMPILE ?= /opt/gcc-arm-8.3-2019.03-x86_64-arm-eabi/bin/arm-eabi-

obj-m += hello.o

all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) clean
