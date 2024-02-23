/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 14. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHATCLIENT_PACKET_H
#define IPK24_CHATCLIENT_PACKET_H

// udp packets will use std::vector<unsigned char>
// tcp packets will use std::string and I think that it is reasonable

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
        ERR = 0xFE,
        BYE = 0xFF
    };

    Type type = CONFIRM;

    virtual void ReadPacketContent() = 0;
};

#endif //IPK24_CHATCLIENT_PACKET_H
