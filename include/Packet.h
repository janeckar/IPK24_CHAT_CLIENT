/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 14. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHATCLIENT_PACKET_H
#define IPK24_CHATCLIENT_PACKET_H

#include <vector>
#include <string>
#include <map>

using namespace std;

/**
 * Interface of packet
 */
class Packet{
  protected:
    virtual void WritePacketContent() = 0;
  public:
    enum Type : unsigned short {
        CONFIRM = 0,
        REPLY = 1,
        AUTH = 2,
        JOIN = 3,
        MSG = 4,
        UNKNOWN = 0xFD, // TODO unsupported packet types maybe make Type int and assign -1 to this
        ERR = 0xFE,
        BYE = 0xFF,
    };
    static const map<Type, const string> type_str;
    static const map<const string, Type> str_type;
    Type type = CONFIRM;

    virtual void ReadPacketContent() = 0;
};

#endif //IPK24_CHATCLIENT_PACKET_H
