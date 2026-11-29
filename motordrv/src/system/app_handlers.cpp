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
#include <mcu.h>
#include <gpio_drv.h>
#include "system_handlers.h"

static int systick_cnt_ = 0;
static int sub_sec_cnt_ = 0;
static int sec_cnt_ = 0;
static uint8_t btn_[4] = {0xff, 0xff, 0xff, 0xff};
static int touch_cnt_ = 0;

extern "C" int getEpoch() { return systick_cnt_; }
extern "C" int getSecCnt() { return sec_cnt_; }
extern "C" uint8_t getBtnState(int idx) { return btn_[idx]; }
extern "C" int getTouchCnt() { return touch_cnt_; }


extern "C" void __attribute__((section(".hard_reset"))) 
SysTick_Handler() {
    SysTick_registers_type *systick = (SysTick_registers_type *)SysTick_BASE;

    read32(&systick->CSR);     // Clear [16] COUNTFLAG
    ++systick_cnt_;
    if (++sub_sec_cnt_ >= 100) {
        sub_sec_cnt_ = 0;
        sec_cnt_++;
    }

    // BTN state trackers:
    btn_[0] <<= 1;
    if (gpio_pin_get(&GPIO_BTN1)) {
        btn_[0] |= 1;
    }
    btn_[1] <<= 1;
    if (gpio_pin_get(&GPIO_BTN2)) {
        btn_[1] |= 1;
    }
    btn_[2] <<= 1;
    if (gpio_pin_get(&GPIO_BTN3)) {
        btn_[2] |= 1;
    }
    btn_[3] <<= 1;
    if (gpio_pin_get(&TOUCH_IRQ)) {
        btn_[3] |= 1;
    }
    if ((btn_[3] & 0x7) == 0x4) {
        touch_cnt_++;
    }
}

// touch controller generates 2HZ intrrupts,
// so this handler is disabled:
extern "C" void __attribute__((section(".hard_reset"))) 
TouchEvent_Handler()
{
    EXTI_registers_type *EXTI = (EXTI_registers_type *)EXTI_BASE;
    touch_cnt_++;
    write32(&EXTI->PR, 1 << 9);  // Clear PC[9] Touch IRQ
    nvic_irq_clear(23);        // EXTI9_5
}
