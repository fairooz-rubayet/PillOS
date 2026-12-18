#ifndef PILLOS_BOARDS_H
#define PILLOS_BOARDS_H

/*
 * Board registry for PillOS.
 * Select a board by defining PILLOS_BOARD_<NAME> at compile time,
 * or pick the matching PlatformIO env which sets it for you.
 *
 * Each row: board id, MCU, core, clock, flash/RAM, default LED, notes
 */

#if defined(PILLOS_BOARD_BLUEPILL_F103)
  #define PILLOS_MCU_NAME   "STM32F103C8T6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_BLACKPILL_F401)
  #define PILLOS_MCU_NAME   "STM32F401CCU6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   84000000UL
#elif defined(PILLOS_BOARD_BLACKPILL_F411)
  #define PILLOS_MCU_NAME   "STM32F411CEU6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32F030)
  #define PILLOS_MCU_NAME   "STM32F030F4P6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32G431)
  #define PILLOS_MCU_NAME   "STM32G431CBU6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_RP2040_PICO)
  #define PILLOS_MCU_NAME   "RP2040"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   133000000UL
#elif defined(PILLOS_BOARD_ESP32C3)
  #define PILLOS_MCU_NAME   "ESP32-C3"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   160000000UL
#elif defined(PILLOS_BOARD_ESP32)
  #define PILLOS_MCU_NAME   "ESP32"
  #define PILLOS_ARCH       "xtensa-lx6"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_ATMEGA328P)
  #define PILLOS_MCU_NAME   "ATmega328P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_CH32V003)
  #define PILLOS_MCU_NAME   "CH32V003F4P6"
  #define PILLOS_ARCH       "riscv32ec"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_NRF52840)
  #define PILLOS_MCU_NAME   "nRF52840"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32F407)
  #define PILLOS_MCU_NAME   "STM32F407VGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   168000000UL
#elif defined(PILLOS_BOARD_STM32L476)
  #define PILLOS_MCU_NAME   "STM32L476RG"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32H743)
  #define PILLOS_MCU_NAME   "STM32H743VIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL
#elif defined(PILLOS_BOARD_STM32WB55)
  #define PILLOS_MCU_NAME   "STM32WB55RG"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_RP2350_PICO2)
  #define PILLOS_MCU_NAME   "RP2350"
  #define PILLOS_ARCH       "cortex-m33/riscv"
  #define PILLOS_CLOCK_HZ   150000000UL
#elif defined(PILLOS_BOARD_ESP32S3)
  #define PILLOS_MCU_NAME   "ESP32-S3"
  #define PILLOS_ARCH       "xtensa-lx7"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_ESP32C6)
  #define PILLOS_MCU_NAME   "ESP32-C6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   160000000UL
#elif defined(PILLOS_BOARD_ATMEGA2560)
  #define PILLOS_MCU_NAME   "ATmega2560"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_SAMD21)
  #define PILLOS_MCU_NAME   "ATSAMD21G18A"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_NRF52832)
  #define PILLOS_MCU_NAME   "nRF52832"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_TEENSY41)
  #define PILLOS_MCU_NAME   "i.MX RT1062 (Teensy 4.1)"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   600000000UL
#elif defined(PILLOS_BOARD_MSP430G2553)
  #define PILLOS_MCU_NAME   "MSP430G2553"
  #define PILLOS_ARCH       "msp430"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_STM32F767)
  #define PILLOS_MCU_NAME   "STM32F767ZIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32L432)
  #define PILLOS_MCU_NAME   "STM32L432KCU6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32F303)
  #define PILLOS_MCU_NAME   "STM32F303K8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F072)
  #define PILLOS_MCU_NAME   "STM32F072RBT6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32G071)
  #define PILLOS_MCU_NAME   "STM32G071RBT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32L053)
  #define PILLOS_MCU_NAME   "STM32L053R8T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32F446)
  #define PILLOS_MCU_NAME   "STM32F446RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32U575)
  #define PILLOS_MCU_NAME   "STM32U575ZIT6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   160000000UL
#elif defined(PILLOS_BOARD_GD32F103)
  #define PILLOS_MCU_NAME   "GD32F103C8T6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   108000000UL
#elif defined(PILLOS_BOARD_ESP8266)
  #define PILLOS_MCU_NAME   "ESP8266"
  #define PILLOS_ARCH       "xtensa-l106"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_ESP32S2)
  #define PILLOS_MCU_NAME   "ESP32-S2"
  #define PILLOS_ARCH       "xtensa-lx7"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_ESP32H2)
  #define PILLOS_MCU_NAME   "ESP32-H2"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   96000000UL
#elif defined(PILLOS_BOARD_ATMEGA32U4)
  #define PILLOS_MCU_NAME   "ATmega32U4"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATTINY85)
  #define PILLOS_MCU_NAME   "ATtiny85"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_SAMD51)
  #define PILLOS_MCU_NAME   "ATSAMD51J19A"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_SAM3X8E)
  #define PILLOS_MCU_NAME   "ATSAM3X8E"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   84000000UL
#elif defined(PILLOS_BOARD_NRF5340)
  #define PILLOS_MCU_NAME   "nRF5340"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   128000000UL
#elif defined(PILLOS_BOARD_RA4M1)
  #define PILLOS_MCU_NAME   "Renesas RA4M1"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_CH32V307)
  #define PILLOS_MCU_NAME   "CH32V307VCT6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   144000000UL
#elif defined(PILLOS_BOARD_RP2040_ZERO)
  #define PILLOS_MCU_NAME   "RP2040 (Zero)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   133000000UL

#elif defined(PILLOS_BOARD_STM32F042)
  #define PILLOS_MCU_NAME   "STM32F042K6T6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F091)
  #define PILLOS_MCU_NAME   "STM32F091RCT6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F103C6)
  #define PILLOS_MCU_NAME   "STM32F103C6T6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F207)
  #define PILLOS_MCU_NAME   "STM32F207ZG"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_STM32F302)
  #define PILLOS_MCU_NAME   "STM32F302R8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F334)
  #define PILLOS_MCU_NAME   "STM32F334R8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F405)
  #define PILLOS_MCU_NAME   "STM32F405RGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   168000000UL
#elif defined(PILLOS_BOARD_STM32F412)
  #define PILLOS_MCU_NAME   "STM32F412ZGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32F429)
  #define PILLOS_MCU_NAME   "STM32F429ZIT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32F746)
  #define PILLOS_MCU_NAME   "STM32F746ZGT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32G030)
  #define PILLOS_MCU_NAME   "STM32G030F6P6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G0B1)
  #define PILLOS_MCU_NAME   "STM32G0B1RET6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G474)
  #define PILLOS_MCU_NAME   "STM32G474RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_STM32H503)
  #define PILLOS_MCU_NAME   "STM32H503RBT6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   250000000UL
#elif defined(PILLOS_BOARD_STM32H563)
  #define PILLOS_MCU_NAME   "STM32H563ZIT6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   250000000UL
#elif defined(PILLOS_BOARD_STM32L011)
  #define PILLOS_MCU_NAME   "STM32L011K4T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L031)
  #define PILLOS_MCU_NAME   "STM32L031K6T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L152)
  #define PILLOS_MCU_NAME   "STM32L152RET6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L412)
  #define PILLOS_MCU_NAME   "STM32L412KBU6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32L452)
  #define PILLOS_MCU_NAME   "STM32L452RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32WL55)
  #define PILLOS_MCU_NAME   "STM32WL55JCI6"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32C031)
  #define PILLOS_MCU_NAME   "STM32C031C6T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32L4R5)
  #define PILLOS_MCU_NAME   "STM32L4R5ZIT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_STM32F769)
  #define PILLOS_MCU_NAME   "STM32F769NIH6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_ESP32P4)
  #define PILLOS_MCU_NAME   "ESP32-P4"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   400000000UL
#elif defined(PILLOS_BOARD_ATMEGA168)
  #define PILLOS_MCU_NAME   "ATmega168P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA1284)
  #define PILLOS_MCU_NAME   "ATmega1284P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA644)
  #define PILLOS_MCU_NAME   "ATmega644P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA8)
  #define PILLOS_MCU_NAME   "ATmega8A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATTINY13)
  #define PILLOS_MCU_NAME   "ATtiny13A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   9600000UL
#elif defined(PILLOS_BOARD_ATTINY84)
  #define PILLOS_MCU_NAME   "ATtiny84A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_NRF52810)
  #define PILLOS_MCU_NAME   "nRF52810"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_NRF52833)
  #define PILLOS_MCU_NAME   "nRF52833"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_NRF9160)
  #define PILLOS_MCU_NAME   "nRF9160"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_SAMD11)
  #define PILLOS_MCU_NAME   "ATSAMD11D14A"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_SAME51)
  #define PILLOS_MCU_NAME   "ATSAME51J19A"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_SAML21)
  #define PILLOS_MCU_NAME   "ATSAML21J18B"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_LPC1768)
  #define PILLOS_MCU_NAME   "NXP LPC1768"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   96000000UL
#elif defined(PILLOS_BOARD_LPC55S69)
  #define PILLOS_MCU_NAME   "NXP LPC55S69"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   150000000UL
#elif defined(PILLOS_BOARD_MAX32630)
  #define PILLOS_MCU_NAME   "MAX32630FTHR"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   96000000UL
#elif defined(PILLOS_BOARD_TM4C123)
  #define PILLOS_MCU_NAME   "TM4C123GH6PM"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_MSP430F5529)
  #define PILLOS_MCU_NAME   "MSP430F5529"
  #define PILLOS_ARCH       "msp430"
  #define PILLOS_CLOCK_HZ   25000000UL
#elif defined(PILLOS_BOARD_CC3220SF)
  #define PILLOS_MCU_NAME   "CC3220SF"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_GD32VF103)
  #define PILLOS_MCU_NAME   "GD32VF103CBT6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   108000000UL
#elif defined(PILLOS_BOARD_CH32V203)
  #define PILLOS_MCU_NAME   "CH32V203C8T6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   144000000UL

#elif defined(PILLOS_BOARD_STM32F030C8)
  #define PILLOS_MCU_NAME   "STM32F030C8T6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F031)
  #define PILLOS_MCU_NAME   "STM32F031K6T6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F038)
  #define PILLOS_MCU_NAME   "STM32F038F6P6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F051)
  #define PILLOS_MCU_NAME   "STM32F051R8T6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F070)
  #define PILLOS_MCU_NAME   "STM32F070RBT6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F071)
  #define PILLOS_MCU_NAME   "STM32F071RBT6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F098)
  #define PILLOS_MCU_NAME   "STM32F098RCT6"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F100)
  #define PILLOS_MCU_NAME   "STM32F100RBT6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   24000000UL
#elif defined(PILLOS_BOARD_STM32F101)
  #define PILLOS_MCU_NAME   "STM32F101C8T6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   36000000UL
#elif defined(PILLOS_BOARD_STM32F105)
  #define PILLOS_MCU_NAME   "STM32F105RBT6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F107)
  #define PILLOS_MCU_NAME   "STM32F107RCT6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F205)
  #define PILLOS_MCU_NAME   "STM32F205RET6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_STM32F215)
  #define PILLOS_MCU_NAME   "STM32F215RET6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_STM32F301)
  #define PILLOS_MCU_NAME   "STM32F301K8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F318)
  #define PILLOS_MCU_NAME   "STM32F318K8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F328)
  #define PILLOS_MCU_NAME   "STM32F328R8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F358)
  #define PILLOS_MCU_NAME   "STM32F358RCT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F373)
  #define PILLOS_MCU_NAME   "STM32F373RCT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F378)
  #define PILLOS_MCU_NAME   "STM32F378CCT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F398)
  #define PILLOS_MCU_NAME   "STM32F398RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL

#elif defined(PILLOS_BOARD_STM32F410)
  #define PILLOS_MCU_NAME   "STM32F410RBT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32F413)
  #define PILLOS_MCU_NAME   "STM32F413ZHT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32F415)
  #define PILLOS_MCU_NAME   "STM32F415RGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   168000000UL
#elif defined(PILLOS_BOARD_STM32F417)
  #define PILLOS_MCU_NAME   "STM32F417VGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   168000000UL
#elif defined(PILLOS_BOARD_STM32F423)
  #define PILLOS_MCU_NAME   "STM32F423RHT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32F427)
  #define PILLOS_MCU_NAME   "STM32F427VIT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32F437)
  #define PILLOS_MCU_NAME   "STM32F437VGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32F439)
  #define PILLOS_MCU_NAME   "STM32F439ZIT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32F469)
  #define PILLOS_MCU_NAME   "STM32F469NIH6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32F479)
  #define PILLOS_MCU_NAME   "STM32F479IIT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32F722)
  #define PILLOS_MCU_NAME   "STM32F722ZET6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32F723)
  #define PILLOS_MCU_NAME   "STM32F723IET6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32F730)
  #define PILLOS_MCU_NAME   "STM32F730R8T6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32F750)
  #define PILLOS_MCU_NAME   "STM32F750N8H6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32F756)
  #define PILLOS_MCU_NAME   "STM32F756ZGT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32F765)
  #define PILLOS_MCU_NAME   "STM32F765VIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32F777)
  #define PILLOS_MCU_NAME   "STM32F777ZIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32F778)
  #define PILLOS_MCU_NAME   "STM32F778AIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   216000000UL
#elif defined(PILLOS_BOARD_STM32G031)
  #define PILLOS_MCU_NAME   "STM32G031K8T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G041)
  #define PILLOS_MCU_NAME   "STM32G041F8P6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL

#elif defined(PILLOS_BOARD_STM32G050)
  #define PILLOS_MCU_NAME   "STM32G050C8T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G061)
  #define PILLOS_MCU_NAME   "STM32G061F8P6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G070)
  #define PILLOS_MCU_NAME   "STM32G070RBT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G081)
  #define PILLOS_MCU_NAME   "STM32G081RBT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G0C1)
  #define PILLOS_MCU_NAME   "STM32G0C1RET6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32G431RB)
  #define PILLOS_MCU_NAME   "STM32G431RBT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_STM32G441)
  #define PILLOS_MCU_NAME   "STM32G441RBT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_STM32G473)
  #define PILLOS_MCU_NAME   "STM32G473RCT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_STM32G483)
  #define PILLOS_MCU_NAME   "STM32G483RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_STM32G491)
  #define PILLOS_MCU_NAME   "STM32G491RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_STM32G4A1)
  #define PILLOS_MCU_NAME   "STM32G4A1RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   170000000UL
#elif defined(PILLOS_BOARD_STM32H723)
  #define PILLOS_MCU_NAME   "STM32H723VGT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   550000000UL
#elif defined(PILLOS_BOARD_STM32H725)
  #define PILLOS_MCU_NAME   "STM32H725VGT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   550000000UL
#elif defined(PILLOS_BOARD_STM32H730)
  #define PILLOS_MCU_NAME   "STM32H730VBT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   550000000UL
#elif defined(PILLOS_BOARD_STM32H742)
  #define PILLOS_MCU_NAME   "STM32H742VGT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL
#elif defined(PILLOS_BOARD_STM32H745)
  #define PILLOS_MCU_NAME   "STM32H745IIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL
#elif defined(PILLOS_BOARD_STM32H747)
  #define PILLOS_MCU_NAME   "STM32H747XIH6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL
#elif defined(PILLOS_BOARD_STM32H750)
  #define PILLOS_MCU_NAME   "STM32H750VBT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL
#elif defined(PILLOS_BOARD_STM32H753)
  #define PILLOS_MCU_NAME   "STM32H753ZIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL
#elif defined(PILLOS_BOARD_STM32H755)
  #define PILLOS_MCU_NAME   "STM32H755IIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL

#elif defined(PILLOS_BOARD_STM32H757)
  #define PILLOS_MCU_NAME   "STM32H757XIH6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   480000000UL
#elif defined(PILLOS_BOARD_STM32H7A3)
  #define PILLOS_MCU_NAME   "STM32H7A3ZIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   280000000UL
#elif defined(PILLOS_BOARD_STM32H7B3)
  #define PILLOS_MCU_NAME   "STM32H7B3ZIT6"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   280000000UL
#elif defined(PILLOS_BOARD_STM32L010)
  #define PILLOS_MCU_NAME   "STM32L010C6T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L051)
  #define PILLOS_MCU_NAME   "STM32L051R8T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L071)
  #define PILLOS_MCU_NAME   "STM32L071RZT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L073)
  #define PILLOS_MCU_NAME   "STM32L073RZT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L151)
  #define PILLOS_MCU_NAME   "STM32L151RET6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L431)
  #define PILLOS_MCU_NAME   "STM32L431KCU6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32L433)
  #define PILLOS_MCU_NAME   "STM32L433RCT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32L451)
  #define PILLOS_MCU_NAME   "STM32L451RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32L475)
  #define PILLOS_MCU_NAME   "STM32L475VGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32L496)
  #define PILLOS_MCU_NAME   "STM32L496ZGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32L4A6)
  #define PILLOS_MCU_NAME   "STM32L4A6ZGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_STM32L4P5)
  #define PILLOS_MCU_NAME   "STM32L4P5ZGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_STM32L552)
  #define PILLOS_MCU_NAME   "STM32L552ZET6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   110000000UL
#elif defined(PILLOS_BOARD_STM32U083)
  #define PILLOS_MCU_NAME   "STM32U083RCT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   56000000UL
#elif defined(PILLOS_BOARD_STM32U535)
  #define PILLOS_MCU_NAME   "STM32U535CBT6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   160000000UL
#elif defined(PILLOS_BOARD_STM32U585)
  #define PILLOS_MCU_NAME   "STM32U585ZIT6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   160000000UL
#elif defined(PILLOS_BOARD_STM32WB15)
  #define PILLOS_MCU_NAME   "STM32WB15CCU6"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   64000000UL

#elif defined(PILLOS_BOARD_STM32WB35)
  #define PILLOS_MCU_NAME   "STM32WB35CEU6"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_STM32WBA55)
  #define PILLOS_MCU_NAME   "STM32WBA55CGU6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32WL54)
  #define PILLOS_MCU_NAME   "STM32WL54JCI6"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_ESP32C2)
  #define PILLOS_MCU_NAME   "ESP32-C2"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_ESP8285)
  #define PILLOS_MCU_NAME   "ESP8285"
  #define PILLOS_ARCH       "xtensa-l106"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_ATMEGA48)
  #define PILLOS_MCU_NAME   "ATmega48P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA88)
  #define PILLOS_MCU_NAME   "ATmega88P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA164P)
  #define PILLOS_MCU_NAME   "ATmega164P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL

#elif defined(PILLOS_BOARD_ATMEGA324P)
  #define PILLOS_MCU_NAME   "ATmega324P"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA1280)
  #define PILLOS_MCU_NAME   "ATmega1280"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATTINY24)
  #define PILLOS_MCU_NAME   "ATtiny24A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ATTINY44)
  #define PILLOS_MCU_NAME   "ATtiny44A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ATTINY88)
  #define PILLOS_MCU_NAME   "ATtiny88"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_NRF52805)
  #define PILLOS_MCU_NAME   "nRF52805"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_NRF52811)
  #define PILLOS_MCU_NAME   "nRF52811"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_NRF52820)
  #define PILLOS_MCU_NAME   "nRF52820"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   64000000UL
#elif defined(PILLOS_BOARD_LPC11U35)
  #define PILLOS_MCU_NAME   "NXP LPC11U35"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_FRDM_K64F)
  #define PILLOS_MCU_NAME   "NXP Kinetis K64F"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_FRDM_KL25Z)
  #define PILLOS_MCU_NAME   "NXP KL25Z"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_TEENSY40)
  #define PILLOS_MCU_NAME   "i.MX RT1062 (Teensy 4.0)"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   600000000UL

#elif defined(PILLOS_BOARD_STM32L082)
  #define PILLOS_MCU_NAME   "STM32L082CZT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   32000000UL
#elif defined(PILLOS_BOARD_STM32L4Q5)
  #define PILLOS_MCU_NAME   "STM32L4Q5ZGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_STM32U5A5)
  #define PILLOS_MCU_NAME   "STM32U5A5ZJT6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   160000000UL
#elif defined(PILLOS_BOARD_STM32C011)
  #define PILLOS_MCU_NAME   "STM32C011F6P6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32C051)
  #define PILLOS_MCU_NAME   "STM32C051C8T6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32C071)
  #define PILLOS_MCU_NAME   "STM32C071RBT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32C091)
  #define PILLOS_MCU_NAME   "STM32C091RCT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32C092)
  #define PILLOS_MCU_NAME   "STM32C092RCT6"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_STM32F303RE)
  #define PILLOS_MCU_NAME   "STM32F303RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F334C8)
  #define PILLOS_MCU_NAME   "STM32F334C8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F401RE)
  #define PILLOS_MCU_NAME   "STM32F401RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   84000000UL
#elif defined(PILLOS_BOARD_STM32F407VG_D1)
  #define PILLOS_MCU_NAME   "STM32F407VG (DISCO)"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   168000000UL
#elif defined(PILLOS_BOARD_STM32F411RE)
  #define PILLOS_MCU_NAME   "STM32F411RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32F412RE)
  #define PILLOS_MCU_NAME   "STM32F412RET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   100000000UL
#elif defined(PILLOS_BOARD_STM32F446ZE)
  #define PILLOS_MCU_NAME   "STM32F446ZET6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_STM32F401RB)
  #define PILLOS_MCU_NAME   "STM32F401RBT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   84000000UL
#elif defined(PILLOS_BOARD_STM32F103RB)
  #define PILLOS_MCU_NAME   "STM32F103RBT6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F103RE)
  #define PILLOS_MCU_NAME   "STM32F103RET6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F103RC)
  #define PILLOS_MCU_NAME   "STM32F103RCT6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_STM32F103VE)
  #define PILLOS_MCU_NAME   "STM32F103VET6"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL

#elif defined(PILLOS_BOARD_ATMEGA162)
  #define PILLOS_MCU_NAME   "ATmega162"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA640)
  #define PILLOS_MCU_NAME   "ATmega640"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA1281)
  #define PILLOS_MCU_NAME   "ATmega1281"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATMEGA2561)
  #define PILLOS_MCU_NAME   "ATmega2561"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_ATTINY2313)
  #define PILLOS_MCU_NAME   "ATtiny2313A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ATTINY4313)
  #define PILLOS_MCU_NAME   "ATtiny4313"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ATTINY261)
  #define PILLOS_MCU_NAME   "ATtiny261A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ATTINY461)
  #define PILLOS_MCU_NAME   "ATtiny461A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ATTINY861)
  #define PILLOS_MCU_NAME   "ATtiny861A"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ATTINY1634)
  #define PILLOS_MCU_NAME   "ATtiny1634"
  #define PILLOS_ARCH       "avr"
  #define PILLOS_CLOCK_HZ   8000000UL
#elif defined(PILLOS_BOARD_ESP32S2MINI)
  #define PILLOS_MCU_NAME   "ESP32-S2 Mini"
  #define PILLOS_ARCH       "xtensa-lx7"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_ESP32S3MINI)
  #define PILLOS_MCU_NAME   "ESP32-S3 Mini"
  #define PILLOS_ARCH       "xtensa-lx7"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_ESP32C3SUPER)
  #define PILLOS_MCU_NAME   "ESP32-C3 SuperMini"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   160000000UL
#elif defined(PILLOS_BOARD_ESP32DOIT)
  #define PILLOS_MCU_NAME   "ESP32 DOIT DevKit V1"
  #define PILLOS_ARCH       "xtensa-lx6"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_ESP32WROVER)
  #define PILLOS_MCU_NAME   "ESP32-WROVER-KIT"
  #define PILLOS_ARCH       "xtensa-lx6"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_NODEMCUV2)
  #define PILLOS_MCU_NAME   "ESP8266 NodeMCU v2"
  #define PILLOS_ARCH       "xtensa-l106"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_D1_MINI)
  #define PILLOS_MCU_NAME   "ESP8266 Wemos D1 mini"
  #define PILLOS_ARCH       "xtensa-l106"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_ESP12E)
  #define PILLOS_MCU_NAME   "ESP8266 ESP-12E"
  #define PILLOS_ARCH       "xtensa-l106"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_SONOFF_BASIC)
  #define PILLOS_MCU_NAME   "ESP8266 Sonoff Basic"
  #define PILLOS_ARCH       "xtensa-l106"
  #define PILLOS_CLOCK_HZ   80000000UL
#elif defined(PILLOS_BOARD_HUZZAH_ESP8266)
  #define PILLOS_MCU_NAME   "ESP8266 Adafruit HUZZAH"
  #define PILLOS_ARCH       "xtensa-l106"
  #define PILLOS_CLOCK_HZ   80000000UL

#elif defined(PILLOS_BOARD_LPC812)
  #define PILLOS_MCU_NAME   "NXP LPC812"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   30000000UL
#elif defined(PILLOS_BOARD_LPC824)
  #define PILLOS_MCU_NAME   "NXP LPC824"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   30000000UL
#elif defined(PILLOS_BOARD_LPC1114)
  #define PILLOS_MCU_NAME   "NXP LPC1114"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_LPC11U24)
  #define PILLOS_MCU_NAME   "NXP LPC11U24"
  #define PILLOS_ARCH       "cortex-m0"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_LPC1347)
  #define PILLOS_MCU_NAME   "NXP LPC1347"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_LPC4088DM)
  #define PILLOS_MCU_NAME   "NXP LPC4088 Display Module"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_FRDM_KL05Z)
  #define PILLOS_MCU_NAME   "NXP KL05Z"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_FRDM_KL27Z)
  #define PILLOS_MCU_NAME   "NXP KL27Z"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_FRDM_KL43Z)
  #define PILLOS_MCU_NAME   "NXP KL43Z"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_FRDM_K20D50M)
  #define PILLOS_MCU_NAME   "NXP K20D50M"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_FRDM_K66F)
  #define PILLOS_MCU_NAME   "NXP K66F"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_FRDM_K82F2)
  #define PILLOS_MCU_NAME   "NXP K82F (v2 env)"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   150000000UL
#elif defined(PILLOS_BOARD_TEENSY30)
  #define PILLOS_MCU_NAME   "MK20DX128 (Teensy 3.0)"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_TEENSY31)
  #define PILLOS_MCU_NAME   "MK20DX256 (Teensy 3.1/3.2)"
  #define PILLOS_ARCH       "cortex-m4"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_TEENSY35)
  #define PILLOS_MCU_NAME   "MK64FX512 (Teensy 3.5)"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_TEENSYLC)
  #define PILLOS_MCU_NAME   "MKL26Z64 (Teensy LC)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_SAMD09)
  #define PILLOS_MCU_NAME   "ATSAMD09D14A"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_SAMC21N)
  #define PILLOS_MCU_NAME   "ATSAMC21N18A"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_SAME54)
  #define PILLOS_MCU_NAME   "ATSAME54P20A"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_SAML10)
  #define PILLOS_MCU_NAME   "ATSAML10E16A"
  #define PILLOS_ARCH       "cortex-m23"
  #define PILLOS_CLOCK_HZ   32000000UL

#elif defined(PILLOS_BOARD_CH32V005)
  #define PILLOS_MCU_NAME   "CH32V005E6R6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_CH32V002)
  #define PILLOS_MCU_NAME   "CH32V002F4P6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_CH32V004)
  #define PILLOS_MCU_NAME   "CH32V004F6P6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_CH32V007)
  #define PILLOS_MCU_NAME   "CH32V007E8R6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_CH32X033)
  #define PILLOS_MCU_NAME   "CH32X033F8P6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_CH32L103)
  #define PILLOS_MCU_NAME   "CH32L103C8T6"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   96000000UL
#elif defined(PILLOS_BOARD_CH59X)
  #define PILLOS_MCU_NAME   "WCH CH592F"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   60000000UL
#elif defined(PILLOS_BOARD_GD32F330)
  #define PILLOS_MCU_NAME   "GD32F330C8T6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   84000000UL
#elif defined(PILLOS_BOARD_GD32F350)
  #define PILLOS_MCU_NAME   "GD32F350CBT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   108000000UL
#elif defined(PILLOS_BOARD_GD32E230)
  #define PILLOS_MCU_NAME   "GD32E230C8T6"
  #define PILLOS_ARCH       "cortex-m23"
  #define PILLOS_CLOCK_HZ   72000000UL
#elif defined(PILLOS_BOARD_GD32E503)
  #define PILLOS_MCU_NAME   "GD32E503RCT6"
  #define PILLOS_ARCH       "cortex-m33"
  #define PILLOS_CLOCK_HZ   180000000UL
#elif defined(PILLOS_BOARD_GD32F403)
  #define PILLOS_MCU_NAME   "GD32F403RGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   168000000UL
#elif defined(PILLOS_BOARD_GD32F450)
  #define PILLOS_MCU_NAME   "GD32F450VGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   200000000UL
#elif defined(PILLOS_BOARD_GD32F470)
  #define PILLOS_MCU_NAME   "GD32F470IGT6"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   240000000UL
#elif defined(PILLOS_BOARD_HIFIVE1)
  #define PILLOS_MCU_NAME   "SiFive FE310 (HiFive1)"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   320000000UL
#elif defined(PILLOS_BOARD_HIFIVE1_REVB)
  #define PILLOS_MCU_NAME   "SiFive FE310 (HiFive1 Rev B)"
  #define PILLOS_ARCH       "riscv32"
  #define PILLOS_CLOCK_HZ   320000000UL
#elif defined(PILLOS_BOARD_MAIX_ONE)
  #define PILLOS_MCU_NAME   "Kendryte K210"
  #define PILLOS_ARCH       "riscv64"
  #define PILLOS_CLOCK_HZ   400000000UL
#elif defined(PILLOS_BOARD_MAIX_BIT)
  #define PILLOS_MCU_NAME   "Kendryte K210 (Maix Bit)"
  #define PILLOS_ARCH       "riscv64"
  #define PILLOS_CLOCK_HZ   400000000UL
#elif defined(PILLOS_BOARD_MAIX_GO)
  #define PILLOS_MCU_NAME   "Kendryte K210 (Maix Go)"
  #define PILLOS_ARCH       "riscv64"
  #define PILLOS_CLOCK_HZ   400000000UL
#elif defined(PILLOS_BOARD_MAX32620)
  #define PILLOS_MCU_NAME   "MAX32620FTHR"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   96000000UL

#elif defined(PILLOS_BOARD_MSP430FR2355)
  #define PILLOS_MCU_NAME   "MSP430FR2355"
  #define PILLOS_ARCH       "msp430"
  #define PILLOS_CLOCK_HZ   24000000UL
#elif defined(PILLOS_BOARD_MSP430FR2433)
  #define PILLOS_MCU_NAME   "MSP430FR2433"
  #define PILLOS_ARCH       "msp430"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_MSP430FR5994)
  #define PILLOS_MCU_NAME   "MSP430FR5994"
  #define PILLOS_ARCH       "msp430"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_MSP430G2231)
  #define PILLOS_MCU_NAME   "MSP430G2231"
  #define PILLOS_ARCH       "msp430"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_MSP430G2744)
  #define PILLOS_MCU_NAME   "MSP430G2744"
  #define PILLOS_ARCH       "msp430"
  #define PILLOS_CLOCK_HZ   16000000UL
#elif defined(PILLOS_BOARD_CC1310LP)
  #define PILLOS_MCU_NAME   "CC1310 LaunchPad (Sub-1GHz)"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_EFM32GG990)
  #define PILLOS_MCU_NAME   "EFM32GG990 (Giant Gecko)"
  #define PILLOS_ARCH       "cortex-m3"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_EFM32HG322)
  #define PILLOS_MCU_NAME   "EFM32HG322 (Happy Gecko)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   25000000UL
#elif defined(PILLOS_BOARD_EFM32WG990)
  #define PILLOS_MCU_NAME   "EFM32WG990 (Wonder Gecko)"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_EFM32ZG222)
  #define PILLOS_MCU_NAME   "EFM32ZG222 (Zero Gecko)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   24000000UL
#elif defined(PILLOS_BOARD_EFR32MG12)
  #define PILLOS_MCU_NAME   "EFR32MG12 (Mighty Gecko)"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   40000000UL
#elif defined(PILLOS_BOARD_SAMV71)
  #define PILLOS_MCU_NAME   "ATSAMV71Q21"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   300000000UL
#elif defined(PILLOS_BOARD_SAMS70)
  #define PILLOS_MCU_NAME   "ATSAMS70N21"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   300000000UL
#elif defined(PILLOS_BOARD_SAME70)
  #define PILLOS_MCU_NAME   "ATSAME70Q21"
  #define PILLOS_ARCH       "cortex-m7"
  #define PILLOS_CLOCK_HZ   300000000UL
#elif defined(PILLOS_BOARD_SODAQ_AUTONOMO)
  #define PILLOS_MCU_NAME   "SAMD21 (SODAQ Autonomo)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_THINGPLUS_SAMD51)
  #define PILLOS_MCU_NAME   "SAMD51 (SparkFun Thing Plus)"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_ITSYBITSY_M4)
  #define PILLOS_MCU_NAME   "SAMD51 (Adafruit ItsyBitsy M4)"
  #define PILLOS_ARCH       "cortex-m4f"
  #define PILLOS_CLOCK_HZ   120000000UL
#elif defined(PILLOS_BOARD_METRO_M0)
  #define PILLOS_MCU_NAME   "SAMD21 (Adafruit Metro M0)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_SEEED_XIAO)
  #define PILLOS_MCU_NAME   "SAMD21 (Seeeduino XIAO)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#elif defined(PILLOS_BOARD_REDBOARD_TURBO)
  #define PILLOS_MCU_NAME   "SAMD21 (SparkFun RedBoard Turbo)"
  #define PILLOS_ARCH       "cortex-m0+"
  #define PILLOS_CLOCK_HZ   48000000UL
#else
  #define PILLOS_MCU_NAME   "unknown"
  #define PILLOS_ARCH       "unknown"
  #define PILLOS_CLOCK_HZ   0UL
#endif

#endif /* PILLOS_BOARDS_H */












