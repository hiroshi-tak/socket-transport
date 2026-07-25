# Socket Communication Framework

TCP / UART 通信を共通インターフェースで扱うC++通信フレームワークです。

独自Packetプロトコル、CRCチェック、MessageTypeによるメッセージ処理を実装し、
TCP通信とUART通信を同じアプリケーション構成で切り替えられる設計となっています。

---

## Features

- TCP Socket通信
- UART Serial通信
- TCP / UART 共通Transport Interface
- 独自Packet Protocol
- Header同期
- Length管理
- CRC8チェック
- MessageType対応
- Binaryデータ送受信
- Packet Parser
- Message Handler分離

```text
            CommunicationManager
                     │
                     ▼
                MessageHandler
                     ▲
                     │
                PacketParser
                     ▲
                     │
                ITransport
          ┌──────────┴──────────┐
          │                     │
    TcpTransport         UartTransport
          │                     │
      TCP Socket          UART Device
```

## Packet Flow
```text
Application
      │
      ▼
createPacket()
      │
serializePacket()
      │
ITransport::send()
      │
-----------------------------
      │
ITransport::receive()
      │
PacketParser
      │
Header Synchronization
Length Check
CRC Validation
Packet Reconstruction
      │
MessageHandler
      │
Application
```

## Packet Format

通信データは以下のPacket形式になります。

### Packet Layout

```text
+--------+-------+--------+---------+------+
| Header | Type  | Length | Payload | CRC  |
+--------+-------+--------+---------+------+
| 2Byte  | 1Byte | 1Byte  | NByte   |1Byte |
+--------+-------+--------+---------+------+

※Header：0xAA55 
```

### MessageType

```cpp
enum class MessageType : uint8_t
{
    TEXT   = 0x01,
    BINARY = 0x02
};
```

### CRC
CRC8 (XOR方式) を採用しています。\
以下を対象に計算する。\
Header + Type + Length + Payload

受信時は以下を実施します。

- Header確認
- Length確認
- CRC計算
- CRC比較

CRCが一致しない場合

```text
CRC Error
```

を出力し、そのPacketは破棄します。

## Build

### Requirements

- Linux / WSL2
- GCC (C++17)
- CMake 3.16+

### 必要なパッケージのインストール
```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    gdb \
    git \
    net-tools \
    netcat-openbsd \
    socat
```

### ビルド
```bash
mkdir build
cd build
cmake ..
make
``` 

## Execute

### TCP Server
```bash
./server
``` 
TCPサーバーを起動し、クライアントからの接続を待ち受けます。
受信したPacketはMessageTypeごとに解析し、
送信元以外の接続中クライアントへ転送します。

### TCP Client 
```bash
./client
``` 
TCPサーバーへ接続し、
TEXTおよびBINARYデータを送信します。

### UART Client
```bash
./uart_client
``` 

#### TEXT Example
入力

```text
hello
```

出力

```text
[TEXT] hello
```

#### BINARY Example
入力

```text
bin 01 02
```

出力

```text
[BINARY] 0x01 0x02
```
### UART

#### 仮想UART作成

##### インストール
```bash
sudo apt install socat
``` 

##### 仮想UART作成:
実行すると仮想シリアルポートが2つ生成されます。
一方をUartTransport、もう一方をcat/xxdで監視します。
```bash
socat -d -d \
PTY,raw,echo=0 \
PTY,raw,echo=0
``` 
##### 出力例
```text
PTY is /dev/pts/8
PTY is /dev/pts/9
```

UartTransportで使用するデバイスを設定します。

```cpp
UartTransport uart(
    "/dev/pts/8",
    115200
);
```

---

#### UART通信確認

テキスト表示

```bash
cat /dev/pts/9
```

バイナリ表示

```bash
xxd -g1 /dev/pts/9
```

## Directory構成
```
socket-transport
├── app
│   ├── CommunicationManager.cpp
│   └── CommunicationManager.h
│
├── common
│   ├── Packet.cpp
│   ├── Packet.h
│   ├── PacketParser.cpp
│   ├── PacketParser.h
│   ├── MessageHandler.cpp
│   └── MessageHandler.h
│
├── transport
│   ├── ITransport.h
│   ├── TcpTransport.cpp
│   ├── TcpTransport.h
│   ├── UartTransport.cpp
│   └── UartTransport.h
│
├── server
│   ├── TcpServer.cpp
│   ├── TcpServer.h
│   └── main.cpp
│
├── client
│   └── main.cpp
│
└── uart
    └── main.cpp
```

## Screenshots

### TCP Communication

```text
            Client A
                │
                ▼
           +-----------+
           |  Server   |
           +-----------+
                ▲         
                │         
            Client B

Serverは受信したPacketを
送信元以外のクライアントへ転送
```

![tcp](docs/images/tcp.png)

### UART Communication

```text
+-------------+     /dev/pts/8
| uart_client |──────────────┐
+-------------+              │
                             │
                           socat
                             │
+-------------+              │
| cat / xxd   |──────────────┘
+-------------+     /dev/pts/9
```

![uart](docs/images/uart.png)


## 静的解析

- ツール：Cppcheck 2.13
- 結果：docs/static-analysis/cppcheck_report.txt

```text
指摘件数：1件

style: Consider using std::accumulate algorithm instead of a raw loop.
```

### 対応方針

`calcCRC()` はCRC計算アルゴリズムを単純なXORループで実装しています。

Cppcheckから `std::accumulate` の利用が提案されていますが、
CRC計算ではループ処理の方がアルゴリズムの意図が分かりやすく、
保守性・可読性を考慮して現状の実装を採用しています。

## 単体テスト

- GoogleTest

### カバレッジ

- Lines : 96.9% (95/98)
- Functions : 100% (7/7)

**レポート**

`build/coverage/index.html`

#### 未カバー行

| ファイル | 行 | 理由 |
|----------|---:|------|
| `Packet.cpp` | 36 | `static_cast<uint8_t>(...)` は独立した実行命令が生成されないため |
| `Packet.cpp` | 60 | 関数終端 (`}`) のため実行されない |
| `PacketParser.cpp` | 12 | `buffer.end()` は `insert()` の引数評価の一部であり、独立した実行命令にならない |

> **実行可能なコードの行カバレッジは 100% です。**
>
> LCOV は実行命令を生成しない行（`static_cast`、関数終端、`buffer.end()` など）も分母に含めるため、行カバレッジは 96.9% と表示されています。