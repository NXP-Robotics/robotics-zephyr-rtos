/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: Apache-2.0
 *
 * Zephyr device-model glue for the NXP UWB subsystem.
 *
 * The NXP transport (uwb_tml_transport.c) exposes plain C entry points that
 * operate on a single global context. The UCI TML layer in
 * subsys/uwb/uci_lib/uwb_tml.c, on the other hand, talks to a `uwb_uci`
 * device resolved from the `zephyr,uwb-uci` chosen node. This file binds the
 * two together by registering a `uwb_uci` device per `nxp,uwb-device`
 * devicetree node, exactly as drivers/uwb/emul does for the emulated
 * backend.
 */

#define DT_DRV_COMPAT nxp_uwb_device

#include <zephyr/device.h>
#include <zephyr/drivers/uwb.h>
#include <zephyr/logging/log.h>

#include "uwb_tml_transport.h"
#include "uwb_tml_status.h"

LOG_MODULE_REGISTER(nxp_uwb_uci, CONFIG_UWB_NXP_LOG_LEVEL);

static int uwb_nxp_uci_open(const struct device *dev)
{
	ARG_UNUSED(dev);

	if (uwb_transport_open() != UWBSTATUS_SUCCESS) {
		LOG_ERR("UWB transport open failed");
		return -EIO;
	}

	return 0;
}

static int uwb_nxp_uci_close(const struct device *dev)
{
	ARG_UNUSED(dev);

	uwb_transport_close();

	return 0;
}

static int uwb_nxp_uci_send(const struct device *dev, uint8_t *buffer, uint16_t bytes_to_write)
{
	ARG_UNUSED(dev);

	return uwb_transport_uci_write(buffer, bytes_to_write);
}

static int uwb_nxp_uci_recv(const struct device *dev, uint8_t *buffer, int bytes_to_read)
{
	ARG_UNUSED(dev);

	return uwb_transport_uci_read(buffer, bytes_to_read);
}

static DEVICE_API(uwb_uci, uwb_nxp_uci_api) = {
	.open = uwb_nxp_uci_open,
	.close = uwb_nxp_uci_close,
	.send = uwb_nxp_uci_send,
	.recv = uwb_nxp_uci_recv,
};

/*
 * Init priority 999 mirrors the emulated backend: the device carries no
 * state of its own, the transport is brought up from uwb_api_initialize()
 * through uwb_uci_open().
 */
#define UWB_NXP_UCI_DEVICE_INIT(inst)                                                              \
	DEVICE_DT_INST_DEFINE(inst, NULL, NULL, NULL, NULL, POST_KERNEL, 999, &uwb_nxp_uci_api);

DT_INST_FOREACH_STATUS_OKAY(UWB_NXP_UCI_DEVICE_INIT)
