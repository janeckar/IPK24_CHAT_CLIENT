/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 14. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_PACKET_H
#define IPK24_CHAT_CLIENT_PACKET_H

#include <vector>
#include <string>
#include <map>

using namespace std;

/**
 * Interface of packet
 */
class Packet{
  public:
    enum Type : unsigned char {
        CONFIRM = 0,
        REPLY = 1,
        AUTH = 2,
        JOIN = 3,
        MSG = 4,
        ERR = 0xFE,
        BYE = 0xFF,
        UNKNOWN = 0xFD // value not in protocol
    };
    static const map<Type, const string> type_str;
    static const map<const string, Type> str_type;
    static const string IS;
    static const string AS;
    static const string FROM;
    static const string USING;
    static const string CRLF;
    static const string OK;
    static const string NOK;

    virtual void WritePacketContent();
    virtual void ReadPacketContent();
    [[nodiscard]] virtual Type GetPacketType() const;
    virtual void PrintPacket() const;
};

#endif //IPK24_CHAT_CLIENT_PACKET_H
