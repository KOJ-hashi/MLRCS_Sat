# MLRCS_Sat.h 
このライブラリは27年度共ロボで改良したMLRCS.hで下部マイコンからprintfした内容を下部マイコンからCAN経由でTOPマイコンにデータを集約し、TOPマイコンをゲートウェイとしてLAN内の各機器へUDPで配信するする  
つまりはパソコンで見れるようにするライブラリです。

## 使い方（下位マイコン・Satellite)
このライブラリは下部マイコン用です。条件として上位マイコンにMLRCS.hがincludeされていることです。
```c
#include "mbed.h"
#include "MLRCS_Sat.h"

CAN can1(PB_5,PB_6,1000000);

Satellite lan1(can1,0x01,1);

int main(){
    while(true){
        lan1.lan.write("%d\n",120);
    }
}
```

## 使い方(上位マイコン・TOP)

```c
#include "MLRCS.hpp"

MLRCS mlrcs;

int main() {
    // MLRCS初期化
    if (mlrcs.init() != 0) {
        return -1;
    }

    // CAN IDと転送先LANチャンネルを登録
    mlrcs.sat_rev(can1, 0x310, 1);
    mlrcs.sat_rev(can1, 0x311, 2);
    mlrcs.sat_rev(can2, 0x320, 3);

    while (true) {
        ThisThread::sleep_for(100ms);
    }
}
```

## 解説  (下位マイコン)
### Satellite lan1(can1,0x01,1)について  
これはlan1に流すための宣言です。引数は(送るcan,CANID,LANの番号)です。  
writeされた内容はCANMassafeとしてTOPマイコンに送られます。その後、TOPでそれぞれのLANに分配され配信されます。  

### lan1.lan.write()について  
（）内はprintfと同じように使うことができます。引数、代入をすることもできます。lan1.lan.writeと少々言いずらいですが...

## 解説（上位マイコン）  
### mlrcs.sat_rev()  
()内の引数は(送られてくるcan,下位マイコンで設定したCANID,LANの番号)です。  
これを最初に書いておくことによって下位マイコンがwriteしたときに、自動的に転送することになります。  

## 注意事項  
下位マイコンから上位マイコンへの経由方法はCANMassageを使用しています。  
しかし、同じCANに上位マイコンからの指令を含んでいます。そのため指令>writeとすることでCANの圧迫を防いでいます（キューを使っています）。そのため高頻度での送信や即効性のある送信には向いていないと思います。  
あくまでログ用として使用してください。
