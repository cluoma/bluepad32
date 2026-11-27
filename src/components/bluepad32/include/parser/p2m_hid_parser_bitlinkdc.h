// SPDX-License-Identifier: Apache-2.0, MIT
// Copyright 2026 Colin Luoma

#ifndef P2M_HID_PARSER_BITLINKDC_H
#define P2M_HID_PARSER_BITLINKDC_H

#include <stdint.h>

#include "parser/uni_hid_parser.h"

// 8BitMods BitLink DC (BLE)
void uni_hid_parser_bitlinkdc_setup(struct uni_hid_device_s* d);
void uni_hid_parser_bitlinkdc_init_report(struct uni_hid_device_s* d);
void uni_hid_parser_bitlinkdc_parse_input_report(struct uni_hid_device_s* d, const uint8_t* report, uint16_t len);

#endif  // P2M_HID_PARSER_BITLINKDC_H
