#include "MLRCS_Sat.h"

#include <cstring>
#include <cstdio>
#include <cstdarg>


SatLANChannel::SatLANChannel(CAN& can, uint16_t can_id,uint8_t channel)
    : can(can), can_id(can_id),channel(channel) {}

size_t SatLANChannel::write(
    const uint8_t* data,
    size_t length
){
    if(data == nullptr || length == 0 || length >8){
        return 0;
    }
    CANMessage msg(
        can_id,
        reinterpret_cast<const char*>(data),
        length,
        CANData,
        CANStandard
    );
    if(can.write(msg) != 1){
        return 0;
    }
    return length;
}

size_t SatLANChannel::write(const char* format,...){
    if(format == nullptr){
        return 0;
    }
    char buffer[9];

    va_list args;
    va_start(args,format);

    int length= vsnprintf(buffer,sizeof(buffer),format,args);
    va_end(args);
    if(length <= 0 || length > 8){
        return 0;
    }
    return write(
        reinterpret_cast<const uint8_t*>(buffer),
        length
    );
}

Satellite::Satellite(CAN& can, uint16_t can_id,uint8_t channel)
    :lan(can,can_id,channel){}
