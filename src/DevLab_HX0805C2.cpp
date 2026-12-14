/**
 * @file DevLab_HX0805C2.cpp
 * @brief DevLab HX0805-C2 vibration sensor driver over DDP/I2C.
 *
 * @author Jonathan Mejorado
 * @organization UNIT Electronics MX
 */

#include "DevLab_HX0805C2.h"

namespace {
constexpr uint8_t kReadActivity = 0x81U;
constexpr uint8_t kGetConfig = 0x82U;
constexpr uint8_t kSetConfig = 0x83U;
constexpr uint8_t kClearActivity = 0x84U;

uint16_t readU16(const uint8_t *bytes) {
    return uint16_t(bytes[0]) | (uint16_t(bytes[1]) << 8);
}
}

bool DevLab_HX0805C2::begin() {
    _verified = false;
    _info = {};
    _bus.setClock(_clock);
    _busReady = _bus.begin();
    if (!_busReady) return false;
    return (_verified = _ddp.matchesExpectedDevice(_address, &_info));
}

bool DevLab_HX0805C2::begin(uint8_t sdaPin, uint8_t sclPin, uint32_t clock) {
    _verified = false;
    _info = {};
    _clock = clock;
    _bus.setClock(_clock);
    _busReady = _bus.begin(sdaPin, sclPin);
    if (!_busReady) return false;
    return (_verified = _ddp.matchesExpectedDevice(_address, &_info));
}

bool DevLab_HX0805C2::beginRecovered(uint8_t sdaPin, uint8_t sclPin, uint32_t timeoutUs, bool restart) {
    _verified = false;
    _info = {};
    _bus.setClock(_clock);
    _busReady = _bus.beginRecovered(sdaPin, sclPin, timeoutUs, restart);
    if (!_busReady) return false;
    return (_verified = _ddp.matchesExpectedDevice(_address, &_info));
}

void DevLab_HX0805C2::printInfo(Print &out) const {
    DevLabDDP::printDeviceInfo(out, _address, _info, _ddp.expectedDeviceId());
}

bool DevLab_HX0805C2::readRaw(uint16_t &rawValue) {
    if (!ensureVerified()) return false;

    uint8_t bytes[2];
    if (!query(CMD_READ_ADC0, bytes, sizeof(bytes), _kAdcResponseDelayMs)) {
        return false;
    }
    const uint16_t value = readU16(bytes);
    if (value > 4095U) return false;
    rawValue = value;
    return true;
}

bool DevLab_HX0805C2::writeStagedValue(uint8_t selector, uint8_t value, uint8_t ackCode) {
    uint8_t ack = 0U;
    if (!query(selector, &ack, 1U, _kStageAckDelayMs) ||
        (ack & 0x0FU) != ackCode) {
        return false;
    }
    ack = 0U;
    if (!query(value, &ack, 1U, _kStoreAckDelayMs) ||
        (ack & 0x0FU) != ackCode) {
        return false;
    }
    return true;
}

bool DevLab_HX0805C2::setPulseTime(uint16_t milliseconds) {
    if (!ensureVerified() || milliseconds % _kPulseUnitMs != 0U) return false;
    const uint16_t units = milliseconds / _kPulseUnitMs;
    if (units < _kPulseUnitsMin || units > _kPulseUnitsMax) return false;
    return writeStagedValue(CMD_SET_TOGGLE_TIME, (uint8_t)units, RESP_TOGGLE_TIME_SET);
}

bool DevLab_HX0805C2::readPulseTime(uint16_t &milliseconds) {
    if (!ensureVerified()) return false;
    uint8_t units = 0U;
    if (!query(CMD_GET_TOGGLE_TIME, &units, 1U, _kConfigReadDelayMs) ||
        units < _kPulseUnitsMin || units > _kPulseUnitsMax) {
        return false;
    }
    milliseconds = (uint16_t)units * _kPulseUnitMs;
    return true;
}

bool DevLab_HX0805C2::sendLedCommand(uint8_t command, uint8_t ackCode) {
    if (!ensureVerified()) return false;
    uint8_t ack = 0U;
    if (!query(command, &ack, 1U, _kLedAckDelayMs)) {
        return false;
    }
    return (ack & 0x0FU) == ackCode;
}

bool DevLab_HX0805C2::ledOn() {
    return sendLedCommand(CMD_USRLED_ON, RESP_USRLED_ON);
}

bool DevLab_HX0805C2::ledOff() {
    return sendLedCommand(CMD_USRLED_OFF, RESP_USRLED_OFF);
}

bool DevLab_HX0805C2::ledPulse() {
    return sendLedCommand(CMD_USRLED_TOGGLE, RESP_USRLED_TOGGLE);
}

bool DevLab_HX0805C2::ensureVerified() {
    if (_verified) return true;
    if (!_busReady) return false;

    const uint32_t now = millis();
    if (now - _lastVerifyMs < 500U) return false;

    _lastVerifyMs = now;
    _verified = _ddp.matchesExpectedDevice(_address, &_info);
    return _verified;
}

bool DevLab_HX0805C2::changeAddress(uint8_t newAddress) {
    if (newAddress < 0x08U || newAddress > 0x77U || !ensureVerified()) return false;
    if (newAddress == _address) return true;
    if (_bus.ping(newAddress)) return false;

    // The device may already have switched addresses when the ACK is missed.
    if (_ddp.setI2cAddress(_address, newAddress)) {
        _address = newAddress;
        return true;
    }
    if (_ddp.matchesExpectedDevice(newAddress, &_info)) {
        _address = newAddress;
        return true;
    }
    _verified = false;
    return false;
}

bool DevLab_HX0805C2::connect(uint8_t address) {
    if (address < 0x08U || address > 0x77U) return false;

    _address = address;
    _verified = false;
    _info = {};
    _lastVerifyMs = millis() - 500U;
    return ensureVerified();
}

uint8_t DevLab_HX0805C2::findDevices(uint8_t *list, uint8_t maxCount) {
    if (!_busReady || !list) return 0U;

    uint8_t total = 0U;
    for (uint8_t address = 0x08U; address <= 0x77U && total < maxCount; ++address) {
        if (_bus.ping(address) && _ddp.matchesExpectedDevice(address)) {
            list[total++] = address;
        }
    }
    return total;
}

bool DevLab_HX0805C2::locate() {
    if (connect(_address)) return true;

    // Adopt a sensor found on the bus only when there is no ambiguity.
    uint8_t found[2];
    if (findDevices(found, 2U) != 1U) return false;
    return connect(found[0]);
}

bool DevLab_HX0805C2::resetFactoryAddress() {
    if (!ensureVerified()) return false;

    // Another device already at the factory address would collide.
    if (_address != kFactoryAddress && _bus.ping(kFactoryAddress)) return false;

    uint8_t ack = 0U;
    if (!query(CMD_RESET_FACTORY, &ack, 1U, _kFactoryResetDelayMs) ||
        (ack & 0x0FU) != RESP_FACTORY_RESET) {
        return false;
    }

    // The restored address takes effect after a restart.
    const bool resetSent = _ddp.writeByte(_address, CMD_RESET);
    _verified = false;
    if (!resetSent) return false;
    delay(_kRestartDelayMs);
    return connect(kFactoryAddress);
}

bool DevLab_HX0805C2::query(uint8_t command, uint8_t *data, uint8_t length, uint16_t delayMs) {
    if (_ddp.readCommand(_address, command, data, length, delayMs)) return true;
    _verified = false;
    return false;
}

bool DevLab_HX0805C2::readActivity(Activity &activity) {
    uint8_t data[2];
    if (!ensureVerified() || !query(kReadActivity, data, sizeof(data), 2U)) return false;
    activity = {(data[0] & 0x01U) != 0U, (data[0] & 0x02U) != 0U,
                (data[0] & 0x04U) != 0U, data[1]};
    return true;
}

bool DevLab_HX0805C2::readConfig(Config &config) {
    uint8_t data[8];
    if (!ensureVerified() || !query(kGetConfig, data, sizeof(data), 2U)) return false;
    config = {readU16(data), readU16(data + 2), data[4],
              uint16_t(data[5] * 10U), data[6], uint16_t(data[7] * 10U)};
    return true;
}

bool DevLab_HX0805C2::setConfig(const Config &config) {
    if (config.openThreshold > 4095U ||
        config.closeThreshold >= config.openThreshold ||
        config.openThreshold - config.closeThreshold < 100 ||
        config.debounceMs > 50U || config.windowMs < 50U ||
        config.windowMs > 2000U || config.windowMs % 10U != 0U ||
        config.minTransitions == 0U || config.holdMs == 0U ||
        config.holdMs > 2550U || config.holdMs % 10U != 0U) {
        return false;
    }

    if (!ensureVerified() || !_ddp.writeByte(_address, kSetConfig)) return false;
    delay(2U);

    // The firmware expects the complete payload in a second I2C frame.
    const uint8_t data[] = {
        uint8_t(config.closeThreshold), uint8_t(config.closeThreshold >> 8),
        uint8_t(config.openThreshold), uint8_t(config.openThreshold >> 8),
        config.debounceMs, uint8_t(config.windowMs / 10U),
        config.minTransitions, uint8_t(config.holdMs / 10U)
    };
    if (!_ddp.writeBytes(_address, data, sizeof(data))) {
        _verified = false;
        return false;
    }

    delay(2U);
    uint8_t status = 0xFFU;
    if (!_ddp.readBytes(_address, &status, 1U)) {
        _verified = false;
        return false;
    }
    return status == DDP_STATUS_OK;
}

bool DevLab_HX0805C2::saveConfig() {
    uint8_t status;
    return ensureVerified() && query(CMD_SAVE_CONFIG, &status, 1U, 100U) &&
           status == DDP_STATUS_OK;
}

bool DevLab_HX0805C2::clearActivity() {
    uint8_t status;
    return ensureVerified() && query(kClearActivity, &status, 1U, 2U) &&
           status == DDP_STATUS_OK;
}

bool DevLab_HX0805C2::readAddress(uint8_t &reportedAddress) {
    return ensureVerified() && _ddp.getI2cAddress(_address, reportedAddress);
}

bool DevLab_HX0805C2::usingStoredAddress(bool &stored) {
    if (!ensureVerified()) return false;
    uint8_t status = 0xFFU;
    if (!query(CMD_GET_I2C_STATUS, &status, 1U, _kConfigReadDelayMs) || status > 1U) return false;
    stored = status == 1U;
    return true;
}

bool DevLab_HX0805C2::restart() {
    if (!ensureVerified() || !_ddp.reset(_address)) return false;
    delay(_kRestartDelayMs);
    return connect(_address);
}
