#include <taihen.h>
#include <psp2kern/kernel/modulemgr.h>
#include <psp2kern/kernel/syscon.h>
#include <psp2kern/kernel/threadmgr.h>
#include <psp2kern/lowio/gpio.h>
#include <psp2kern/power.h>

#define LED_ORANGE 0
#define LED_BLUE 0x40

void _start() __attribute__ ((weak, alias ("module_start")));

int module_get_export_func(SceUID pid, const char *modname, uint32_t libnid, uint32_t funcnid, uintptr_t *func);

static int (*sceSysconSetChargeLedCtrl)(int enable);

static int led_thread(SceSize args, void *argp)
{
	int board;

	ksceKernelDelayThread(10 * 1000 * 1000);
	ksceSysconWaitInitialized();

	board = (ksceSysconGetHardwareInfo() >> 16) & 0xFF;
	if (board != 0x40 && board != 0x60)
		return 0;

	module_get_export_func(KERNEL_PID, "SceSyscon", 0x60A35F64, 0x9CA6EB70, (uintptr_t *)&sceSysconSetChargeLedCtrl);
	if (!sceSysconSetChargeLedCtrl)
		return 0;

	ksceSysconCtrlLED(LED_BLUE, 1);
	ksceGpioPortSet(0, 7);

	while (1) {
		sceSysconSetChargeLedCtrl(1);
		ksceSysconCtrlLED(LED_ORANGE, 1);

		if (kscePowerIsBatteryCharging() > 0)
			ksceGpioPortSet(0, 7);

		ksceKernelDelayThread(2 * 1000 * 1000);
	}
}

int module_start(SceSize argc, const void *args)
{
	SceUID thid = ksceKernelCreateThread("magentacharge", led_thread, 0x10000100, 0x2000, 0, 0, NULL);
	if (thid >= 0)
		ksceKernelStartThread(thid, 0, NULL);

	return SCE_KERNEL_START_SUCCESS;
}

int module_stop(SceSize argc, const void *args)
{
	return SCE_KERNEL_STOP_FAIL;
}
