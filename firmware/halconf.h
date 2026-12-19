// Copyright 2025
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* The OLED hangs off the XIAO's I2C pins (D4/D5) which are RP2040 I2C1. */
#define HAL_USE_I2C TRUE

#include_next <halconf.h>
