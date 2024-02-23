/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 22. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_TCP_PACKET_H
#define IPK24_CHAT_CLIENT_TCP_PACKET_H

#include <string>
#include "Packet.h"

class TCP_Packet : public Packet {
  protected:
    string msg;
    void WritePacketContent() override;
  public:
    const string & GetPacketContent();
    void ReadPacketContent() override;
    static Packet::Type GetPacketType(string msg_str);
};

#endif //IPK24_CHAT_CLIENT_TCP_PACKET_H
