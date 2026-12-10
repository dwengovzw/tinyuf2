/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2020 Ha Thach (tinyusb.org) for Adafruit Industries
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef DWENGUINO_V3_H_
#define DWENGUINO_V3_H_

//--------------------------------------------------------------------+
// Button
//--------------------------------------------------------------------+

// S (UF2) button. Hold/press this button after reset to enter UF2 mode.
#define PIN_BUTTON_UF2        38

// C (BOOT) is on IO0 and is primarily the ESP32 ROM-download button.
// It should not be used as PIN_BUTTON_UF2 unless the reset timing is tested
// and the dedicated S (UF2) button is omitted.

// The board currently has no GPIO 1-bit double-reset RC circuit.
// #define PIN_DOUBLE_RESET_RC

//--------------------------------------------------------------------+
// LED
//--------------------------------------------------------------------+

// Dwenguino v3 uses eight LEDs through TCA9555, not a direct WS2812/NeoPixel
// strip. The expander is not available as the ESP32-level TinyUF2 LED API,
// so no direct LED pin is configured here.
// #define LED_PIN               42
// #define LED_STATE_ON          1

//--------------------------------------------------------------------+
// USB UF2
//--------------------------------------------------------------------+

// TODO: replace the Espressif placeholder pair once the product PID is approved.
// Do not ship these placeholder IDs as Dwenguino v3 product IDs.
#define USB_VID           0x303A
#define USB_PID           0x7002
#define USB_MANUFACTURER  "Dwengo"
#define USB_PRODUCT       "Dwenguino v3"

#define UF2_PRODUCT_NAME  USB_MANUFACTURER " " USB_PRODUCT
#define UF2_BOARD_ID      "Dwenguino-v3"
#define UF2_VOLUME_LABEL  "DWENGUINO3"
#define UF2_INDEX_URL     "https://dwengo.org"

#endif
