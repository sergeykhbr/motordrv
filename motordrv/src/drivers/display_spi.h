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
#pragma once

#include <gardemarin.h>
#include <prjtypes.h>
#include <fwlist.h>
#include <fwobject.h>
#include <FwAttribute.h>
#include <SensorInterface.h>
#include <IrqInterface.h>
#include <DisplayInterface.h>
#include <mcu.h>
#include <gpio_drv.h>


class DisplaySPI : public FwObject,
                   public IrqHandlerInterface,
                   public DisplayInterface {
 public:
    DisplaySPI(const char *name);

    // FwObject interface:
    virtual void Init() override;
    virtual void PostInit() override;

    // IrqHandlerInterface: SPI tx is empty
    virtual void handleInterrupt() override;

    // IDisplayInterface
    virtual void clearRegion(int x1, int y1, int x2, int y2, uint16_t clr) override;
    virtual void drawRegion(int x1, int y1, int x2, int y2, uint16_t *buf) override;
    virtual void outputText24Line(const char *str, int linepos, int symbpos, uint32_t clr, uint32_t bkgclr) override;
    virtual void outputText16Line(const char *str, int linepos, int symbpos, uint32_t clr, uint32_t bkgclr) override;

 public:
    // Common methods:
    virtual uint32_t getTouchXY();

 protected:
    virtual void outputTextLine(const uint8_t *arr, uint8_t fontsz,
                                const char *str, int linepos,
                                int symbpos,
                                uint32_t clr, uint32_t bkgclr);

    virtual uint16_t write_cmd_data(const gpio_pin_type *csn, uint8_t cmd, uint8_t *data, int sz);
    virtual uint8_t write_data_poll(uint8_t data);
    virtual uint8_t write_byte(uint8_t byte);

    class TouchAttribute : public FwAttribute {
     public:
        TouchAttribute(DisplaySPI *parent, const char *name)
            : FwAttribute(name), parent_(parent) {}
        virtual void pre_read() override;
     protected:
        DisplaySPI *parent_;
    };


 protected:

    virtual void init_ili9341();
    virtual void set_address(uint16_t xstart, uint16_t xend,
                           uint16_t ystart, uint16_t yend);
    virtual void symb2buff(const uint8_t *chbuf,
                           int row,
                           int col,
                           int w,
                           int h,
                           uint16_t clr,
                           uint16_t bkg);
    virtual void readSpiTouchXY();
    virtual uint32_t raw2height(uint32_t raw);
    virtual uint32_t raw2width(uint32_t raw);

 protected:
    TouchAttribute touch_;
    uint16_t fb_[24 * 12];   // one symbol
    int touchCnt_;
    uint32_t touchXY_;
};

