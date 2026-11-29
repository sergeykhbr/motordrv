/*
 *  Copyright 2026 Sergey Khabarov, sergeykhbr@gmail.com
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#include <prjtypes.h>
#include <stdio.h>
#include <string.h>
#include <stm32f4xx_map.h>
#include <fwapi.h>
#include <fwobject.h>
#include <fwattribute.h>
#include <gpio_drv.h>
#include <app_common.h>
#include <vprintfmt.h>
#include <DisplayInterface.h>

extern "C" int epoch2sec(int epoch) { return epoch / 100; }

static void init_systick() {
    SysTick_registers_type *systick = (SysTick_registers_type *)SysTick_BASE;
    uint32_t t1;

    // SysClock at 72 MHz
    t1 = system_clock_hz() / 100;   // 100 Hz, SysTick is 24-bits width
    write32(&systick->RVR, t1);         // reload value
    write32(&systick->CVR, t1);         // current value

    t1 = (1 << 2)      // CLKSOURCE: SysTick uses CPU clock (default 1)
       | (1 << 1)       // TICKINT: enable interrupt
       | 1;            // ENABLE:
    write32(&systick->CSR, t1);
}

extern "C" int fwmain(int argcnt, char *args[]) {
    DisplayInterface *idisp;

    init_systick();
    EnableIrqGlobal();

    fw_init();

    gpio_pin_as_input(&GPIO_BTN1,
                      GPIO_SLOW,
                      GPIO_PULL_UP);
    gpio_pin_as_input(&GPIO_BTN2,
                      GPIO_SLOW,
                      GPIO_PULL_UP);
    gpio_pin_as_input(&GPIO_BTN3,
                      GPIO_SLOW,
                      GPIO_PULL_UP);

    gpio_pin_as_output(&GPIO_RELAIS1,
                       GPIO_NO_OPEN_DRAIN,
                       GPIO_FAST,
                       GPIO_NO_PUSH_PULL);
    gpio_pin_as_output(&GPIO_RELAIS2,
                       GPIO_NO_OPEN_DRAIN,
                       GPIO_FAST,
                       GPIO_NO_PUSH_PULL);

    gpio_pin_as_input(&TOUCH_IRQ,
                      GPIO_SLOW,
                      GPIO_NO_PUSH_PULL);

    idisp = reinterpret_cast<DisplayInterface *>(
            fw_get_object_interface("disp0", "DisplayInterface"));

    int tcnt = getSecCnt();
    int flag = 0;
    while(1) {
        if (tcnt != getSecCnt()) {
            tcnt = getSecCnt();
            flag++;
            if (flag & 1) {
                //gpio_pin_set(&RELAIS1);
                //gpio_pin_set(&RELAIS2);
            } else {
                //gpio_pin_clear(&RELAIS1);
                //gpio_pin_clear(&RELAIS2);
            }

            if (idisp) {
                char tstr[41];
                snprintf_lib(tstr, sizeof(tstr), "BTN1:%08x", getBtnState(0));
                idisp->outputText24Line(tstr, 50, 60, CLR_BLUE, CLR_BLACK);

                snprintf_lib(tstr, sizeof(tstr), "BTN2:%08x", getBtnState(1));
                idisp->outputText24Line(tstr, 74, 60, CLR_BLUE, CLR_BLACK);

                snprintf_lib(tstr, sizeof(tstr), "BTN3:%08x", getBtnState(2));
                idisp->outputText24Line(tstr, 98, 60, CLR_BLUE, CLR_BLACK);

                FwAttribute *atr = reinterpret_cast<FwAttribute *>(
                                  fw_get_object_attribute("disp0", "touch"));
                if (atr) {
                    uint32_t xy = atr->to_uint32();
                    snprintf_lib(tstr, sizeof(tstr), "TOUCH:%0d [%d,%d]",
                                 gpio_pin_get(&TOUCH_IRQ),
                                 xy >> 16,
                                 xy & 0xFFFF);
                    idisp->outputText24Line(tstr, 122, 60, CLR_BLUE, CLR_BLACK);
                } else {
                    snprintf_lib(tstr, sizeof(tstr), "TOUCH:%0d", gpio_pin_get(&TOUCH_IRQ));
                    idisp->outputText24Line(tstr, 122, 60, CLR_BLUE, CLR_BLACK);
                }

            }
        }
    }

    return 0;
}

