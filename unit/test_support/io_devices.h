#ifndef CPU_TEST_IO_DEVICES_H
#define CPU_TEST_IO_DEVICES_H

#include <cstdint>

class Io_devices {
public:
    uint8_t Read_device(uint8_t device_number);
    void Write_device(uint8_t device_number, uint8_t data);
};

#endif
