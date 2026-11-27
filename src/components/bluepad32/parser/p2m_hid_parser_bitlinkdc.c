// SPDX-License-Identifier: Apache-2.0, MIT
// Copyright 2026 Colin Luoma

#include "parser/p2m_hid_parser_bitlinkdc.h"

#include <string.h>

#include "controller/uni_controller.h"
#include "uni_common.h"
#include "uni_hid_device.h"
#include "uni_log.h"

#define BITLINKDC_INPUT_REPORT_ID 0x01

#define BITLINKDC_BUTTON_A BIT(0)
#define BITLINKDC_BUTTON_B BIT(1)
#define BITLINKDC_BUTTON_X BIT(2)
#define BITLINKDC_BUTTON_Y BIT(3)
#define BITLINKDC_BUTTON_START BIT(7)

#define BITLINKDC_HAT_MASK 0x0f
#define BITLINKDC_HAT_MAX 7

typedef struct __attribute__((packed)) {
    uint8_t report_id;
    uint16_t buttons;
    uint8_t hat;  // low nibble only, high nibble is padding
    uint8_t x, y;
    uint8_t rx, ry;
    uint8_t z;   // left trigger
    uint8_t rz;  // right trigger
} bitlinkdc_input_report_t;
_Static_assert(sizeof(bitlinkdc_input_report_t) == 10, "BitLinkDC input report is 10 bytes, report ID included");

void uni_hid_parser_bitlinkdc_setup(uni_hid_device_t* d)
{
    uni_controller_t* ctl = &d->controller;
    memset(ctl, 0, sizeof(*ctl));

    ctl->klass = UNI_CONTROLLER_CLASS_GAMEPAD;
    uni_hid_device_set_ready_complete(d);
}

void uni_hid_parser_bitlinkdc_init_report(uni_hid_device_t* d)
{
    ARG_UNUSED(d);
}

void uni_hid_parser_bitlinkdc_parse_input_report(uni_hid_device_t* d, const uint8_t* report, uint16_t len)
{
    if (len < sizeof(bitlinkdc_input_report_t) || report[0] != BITLINKDC_INPUT_REPORT_ID)
        return;

    uni_controller_t* ctl = &d->controller;

    bitlinkdc_input_report_t r;
    memcpy(&r, report, sizeof(r));

    ctl->gamepad.dpad = 0;
    ctl->gamepad.buttons = 0;
    ctl->gamepad.misc_buttons = 0;

    if (r.buttons & BITLINKDC_BUTTON_A) ctl->gamepad.buttons |= BUTTON_A;
    if (r.buttons & BITLINKDC_BUTTON_B) ctl->gamepad.buttons |= BUTTON_B;
    if (r.buttons & BITLINKDC_BUTTON_X) ctl->gamepad.buttons |= BUTTON_X;
    if (r.buttons & BITLINKDC_BUTTON_Y) ctl->gamepad.buttons |= BUTTON_Y;

    if (r.buttons & BITLINKDC_BUTTON_START) ctl->gamepad.misc_buttons |= MISC_BUTTON_START;

    const uint8_t hat = r.hat & BITLINKDC_HAT_MASK;
    if (hat <= BITLINKDC_HAT_MAX)
        ctl->gamepad.dpad = uni_hid_parser_hat_to_dpad(hat);

    // 0-255 with 0x80 centered, to bluepad32's -512 to 511
    ctl->gamepad.axis_x = (r.x - 128) * 4;
    ctl->gamepad.axis_y = (r.y - 128) * 4;
    ctl->gamepad.axis_rx = (r.rx - 128) * 4;
    ctl->gamepad.axis_ry = (r.ry - 128) * 4;

    // 0-255, to bluepad32's 0 to 1023
    ctl->gamepad.brake = r.z * 4;
    ctl->gamepad.throttle = r.rz * 4;
}
