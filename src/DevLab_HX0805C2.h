/**
 * @file DevLab_HX0805C2.h
 * @brief DevLab HX0805-C2 vibration sensor driver over DDP/I2C.
 *
 * @author Jonathan Mejorado
 * @organization UNIT Electronics MX
 */

#ifndef DEVLAB_HX0805C2_H
#define DEVLAB_HX0805C2_H

#pragma once

#include "DevLabDDP.h"
#include "DevLabDDPConsole.h"
#include "DevLab_I2C_Orchestrator.h"

#ifndef CMD_USRLED_ON
#error "DevLab_HX0805C2 requires a newer DevLabDDP (user LED commands). Update DevLabDDP in the Library Manager."
#endif


class DevLab_HX0805C2 {
public:
    /** I2C address of the sensor as shipped, and after resetFactoryAddress(). */
    static constexpr uint8_t kFactoryAddress = 0x25U;
    static constexpr uint8_t DEFAULT_ADDRESS = kFactoryAddress;
    static constexpr uint16_t DEVICE_ID = DevLabDDP::DEVICE_HX0805;

    explicit DevLab_HX0805C2(TwoWire &wire = Wire, uint8_t address = kFactoryAddress, uint32_t clock = 400000UL)
    : _bus(wire, clock), _ddp(_bus, DevLabDDP::DEVICE_HX0805), _address(address), _clock(clock) {}

    DevLab_HX0805C2(const DevLab_HX0805C2 &) = delete;
    DevLab_HX0805C2 &operator=(const DevLab_HX0805C2 &) = delete;

    bool begin();
    bool begin(uint8_t sdaPin, uint8_t sclPin, uint32_t clock = 400000UL);
    bool beginRecovered(uint8_t sdaPin, uint8_t sclPin, uint32_t timeoutUs = 20000, bool restart = false);
    /* readConfig() and setConfig() need module firmware 1.1, or 2.1 or newer. */

    /** Reads the 12-bit ADC count on PA2. */
    bool readRaw(uint16_t &rawValue);

    struct Activity {
        bool active;
        bool contactClosed;
        bool overflow;
        uint8_t transitions;
    };

    struct Config {
        uint16_t closeThreshold;
        uint16_t openThreshold;
        uint8_t debounceMs;
        uint16_t windowMs;
        uint8_t minTransitions;
        uint16_t holdMs;
    };

    bool readActivity(Activity &activity);
    bool readConfig(Config &config);
    /** Applies settings in RAM. Call saveConfig() to persist them. */
    bool setConfig(const Config &config);
    bool saveConfig();
    bool clearActivity();

    /**
     * Sets the duration of the built-in indicator pulse, in milliseconds.
     * Accepted values: 25 to 1000 in steps of 25 (other values return false).
     * The value is stored in the device and kept after a power cycle.
     */
    bool setPulseTime(uint16_t milliseconds);

    /** Reads the stored pulse duration in milliseconds (25 to 1000). */
    bool readPulseTime(uint16_t &milliseconds);

    /**
     * Built-in indicator LED (PB5). Each call returns true only when the
     * device acknowledges the command. The device cannot report whether the
     * LED is currently lit, so there is no state read-back.
     */

    /** Turns the indicator LED on and leaves it on. */
    bool ledOn();

    /** Turns the indicator LED off. */
    bool ledOff();

    /**
     * Lights the indicator LED for the stored pulse time (see setPulseTime)
     * and turns it off by itself. Returns false while a previous pulse is
     * still running.
     */
    bool ledPulse();


    bool busReady() const { return _busReady; }
    bool isConnected() { return ensureVerified(); }
    const DevLabDDP::DeviceInfo &deviceInfo() const { return _info; }
    void printInfo(Print &out = Serial) const;


    /* I2C address management */

    /** Address this object currently talks to. */
    uint8_t address() const { return _address; }

    /** Talks to the sensor at another address. Does not change the sensor. */
    bool connect(uint8_t address);

    /**
     * Connects to the sensor even if its address was changed: tries the current
     * address first and otherwise searches the bus. Returns false when no
     * sensor, or more than one, is found. Do not use it with several sensors
     * on the same bus; give each object its own address instead.
     */
    bool locate();

    /** Address reported by the module. */
    bool readAddress(uint8_t &reportedAddress);

    /** Reports whether the sensor uses an address stored in flash (true) or
     *  the factory address (false). */
    bool usingStoredAddress(bool &stored);

    /** Restarts the sensor and waits until it answers again. Settings applied
     *  with setConfig() and not saved are lost. */
    bool restart();

    /** Stores a new address (0x08..0x77) in the sensor. */
    bool changeAddress(uint8_t newAddress);

    /**
     * Restores kFactoryAddress and restarts the sensor. Also restores factory activity settings. Returns false if another device already uses that address.
     */
    bool resetFactoryAddress();

    /** Writes the addresses of the HX0805-C2 sensors on the bus into list. */
    uint8_t findDevices(uint8_t *list, uint8_t maxCount);

    /* Old names, kept so existing sketches still build. */
    __attribute__((deprecated("use connect()")))
    bool setAddress(uint8_t address) { return connect(address); }

    DevLabDDP::Master &protocol() { return _ddp; }
    DevLab_I2C_Orchestrator &bus() { return _bus; }


private:
    DevLab_I2C_Orchestrator _bus;
    DevLabDDP::Master _ddp;
    static constexpr uint16_t _kAdcResponseDelayMs = 2U;
    static constexpr uint16_t _kConfigReadDelayMs = 5U;
    static constexpr uint16_t _kStageAckDelayMs = 10U;
    static constexpr uint16_t _kStoreAckDelayMs = 20U;
    static constexpr uint16_t _kLedAckDelayMs = 2U;
    static constexpr uint16_t _kFactoryResetDelayMs = 100U;
    static constexpr uint16_t _kRestartDelayMs = 300U;
    static constexpr uint16_t _kPulseUnitMs = 25U;
    static constexpr uint16_t _kPulseUnitsMin = 1U;
    static constexpr uint16_t _kPulseUnitsMax = 40U;

    // Two-step DDP setter: the selector is acknowledged first, then the value
    // is written and acknowledged again once the device has stored it.
    bool writeStagedValue(uint8_t selector, uint8_t value, uint8_t ackCode);
    bool query(uint8_t command, uint8_t *data, uint8_t length, uint16_t delayMs);
    // Sends a one-byte LED command and checks the acknowledgement code.
    bool sendLedCommand(uint8_t command, uint8_t ackCode);

    bool ensureVerified();
    uint32_t _lastVerifyMs = 0;
    uint8_t _address;
    uint32_t _clock;
    bool _busReady = false;
    bool _verified = false;
    DevLabDDP::DeviceInfo _info;
};


#endif
