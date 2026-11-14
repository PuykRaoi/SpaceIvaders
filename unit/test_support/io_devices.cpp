#include "io_devices.h"

#include <stdexcept>

uint8_t Io_devices::Read_device(uint8_t)
{
    throw std::logic_error("CPU unit test attempted an unsupported I/O read");
}

void Io_devices::Write_device(uint8_t, uint8_t)
{
    throw std::logic_error("CPU unit test attempted an unsupported I/O write");
}
