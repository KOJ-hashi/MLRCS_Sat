#ifndef INCLUDE_MLRCS_SAT_H_
#define INCLUDE_MLRCS_SAT_H_

#include "mbed.h"

#include <cstdint>
#include <cstddef>

class SatLANChannel{
    public:
    SatLANChannel(CAN& can,uint16_t can_id);

    size_t write(const uint8_t* data, size_t length);
    size_t write(const char* format,...);

    private:
    CAN& can;
    uint16_t can_id;
};

class Satellite{
    public:
    Satellite(CAN& can,uint16_t can_id);
    SatLANChannel lan;
};

#endif
