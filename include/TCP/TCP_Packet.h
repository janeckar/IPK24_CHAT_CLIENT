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
  protected:
    string _msg;
  public:
    const string &msg = _msg;

    TCP_Packet(const string &msg);
    const string & GetPacketContent();
    static Packet::Type GetPacketType(const string & msg_str);
};

#endif //IPK24_CHAT_CLIENT_TCP_PACKET_H
