#ifndef INCLUDE_MLRCS_SAT_H_
#define INCLUDE_MLRCS_SAT_H_

#include "mbed.h"

#include <cstdint>
#include <cstddef>

class SatLANChannel{
    public:
    SatLANChannel(CAN& can,uint16_t can_id,uint8_t channel);

    size_t write(const uint8_t* data, size_t length);
    size_t write(const char* format,...);

    private:
    struct CANPacket{
        uint16_t id;
        uint8_t length;
        uint8_t data[8];
    };

    static constexpr uint32_t QUEUE_SIZE = 16;

    CAN& can;
    uint16_t can_id;
    uint8_t channel;

    MemoryPool<CANPacket,QUEUE_SIZE> tx_pool;
    Queue<CANPacket,QUEUE_SIZE>tx_queue;

    //CAN送信用thread
    Thread tx_thread;
    void tx_worker();
};

class Satellite{
    public:
    Satellite(CAN& can,uint16_t can_id,uint8_t channel);
    SatLANChannel lan;
};

#endif
