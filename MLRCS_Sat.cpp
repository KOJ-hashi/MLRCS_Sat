
#include "MLRCS_Sat.h"

#include <cstdio>
#include <cstdarg>
#include <cstring>

SatLANChannel::SatLANChannel(
    CAN& can,
    uint16_t can_id,
    uint8_t channel
)
    : can(can),
      can_id(can_id),
      channel(channel)
{
    // CAN送信専用スレッドを起動
    tx_thread.start(callback(this, &SatLANChannel::tx_worker));
}


// データをキューに登録
size_t SatLANChannel::write(const uint8_t* data,size_t length){
    if(data == nullptr || length == 0 || length > 8){
        return 0;
    }
    // キュー用メモリを確保
    CANPacket* packet = tx_pool.try_alloc();//多分メモリを開けてるんだろうなぁ
    if(packet == nullptr){
        return 0;
    }

    packet->id = can_id;
    packet->length = static_cast<uint8_t>(length);

    memcpy(packet->data, data, length);

    // 待ち時間0でキューに登録
    if(tx_queue.put(packet, 0) != osOK){//osOKとは？？？
        tx_pool.free(packet);
        return 0;
    }
    return length;
}

size_t SatLANChannel::write(const char* format, ...){
    if(format == nullptr){
        return 0;
    }

    char buffer[9];

    va_list args;
    va_start(args, format);

    int length = vsnprintf(buffer, sizeof(buffer), format, args);

    va_end(args);

    if(length <= 0 || length > 8){
        return 0;
    }

    return write(
        reinterpret_cast<const uint8_t*>(buffer),
        static_cast<size_t>(length)
    );
}

//CAN送信用Thread
void SatLANChannel::tx_worker(){

    while(true){
        osEvent evt = tx_queue.get();

        if(evt.status != osEventMessage){
            continue;
        }

        CANPacket* packet =
            static_cast<CANPacket*>(evt.value.p);

        CANMessage msg(
            packet->id,
            reinterpret_cast<const char*>(packet->data),
            packet->length,
            CANData,
            CANStandard
        );

        // CAN送信を最大3回試行
        bool sent = false;

        for(int retry = 0; retry < 3; retry++){

            if(can.write(msg) == 1){
                sent = true;
                break;
            }

            ThisThread::sleep_for(1ms);
        }

        // 使用済みメモリを解放
        tx_pool.free(packet);

        // 診断通信の送信頻度を抑制
        if(sent){
            ThisThread::sleep_for(5ms);
        }
    }
}


Satellite::Satellite(
    CAN& can,
    uint16_t can_id,
    uint8_t channel
)
    : lan(can, can_id, channel)
{}
