/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_TCP_PACKET_H
#define IPK24_CHAT_CLIENT_TCP_PACKET_H

#include <string>
#include "../Packet.h"

class TCP_Packet : public Packet {
  public:
    enum ERROR : uint8_t {
        E_TYPE    = 0b0000'0001,
        E_ID      = 0b0000'0010,
        E_DNAME   = 0b0000'0100,
        E_SECRET  = 0b0000'1000,
        E_CONTENT = 0b0001'0000,
        E_FORMAT  = 0b0010'0000,
        E_CRLF    = 0b0100'0000,
        E_NONE    = 0
    };
  private:
    string msg;
    uint8_t errors = E_NONE; // todo maybe not needed and i could use exceptions
    Packet::Type type = UNKNOWN;
    vector<string> contents;

    bool ReadType(int & index);
    bool ReadID(int & index);
    bool ReadDName(int & index);
    bool ReadSecret(int & index);
    bool ReadContent(int & index);
    bool ReadAS(int & index);
    bool ReadIs(int & index);
    bool ReadFrom(int & index);
    bool ReadCRLF(int & index);
  public:
    const string & GetMsg() { return msg; };

    TCP_Packet();
    TCP_Packet(const string &msg);
    const string & GetPacketContent();
    static Packet::Type GetPacketType(const string & msg_str);
    void WritePacketContent() override;
    void ReadPacketContent() override;
    [[nodiscard]] Type GetPacketType() const override;
    void PrintPacket() const override;
};

#endif //IPK24_CHAT_CLIENT_TCP_PACKET_H
