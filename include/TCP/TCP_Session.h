/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_TCP_SESSION_H
#define IPK24_CHAT_CLIENT_TCP_SESSION_H

#include "../Session.h"
#include "../TCP/TCP_Transmission.h"
#include "../helpful_functions.h"
#include "../Command.h"


class TCP_Session : public Session {
  protected:
    virtual void ProcessErr(TCP_Packet & sentPacket, TCP_Transmission & transmission, const string & errMsg);
    virtual void ProcessBye(TCP_Packet & sentPacket, TCP_Transmission & transmission);
    void SendByePacket(TCP_Packet & sentPacket, TCP_Transmission & transmission);
    void SendErrPacket(TCP_Packet & sentPacket, TCP_Transmission &transmission, const string & errMsg);
  public:
    TCP_Session() = default;
    virtual void HandleCommand(Command & cmd, TCP_Packet & sentPacket, TCP_Transmission & transmission);
    virtual void HandleStartOrAuth(TCP_Packet & sentPacket, TCP_Transmission & transmission);
    virtual void HandleAuthorized(TCP_Packet & sentPacket, TCP_Transmission & transmission);
    virtual void HandleSigint(TCP_Packet & sentPacket, TCP_Transmission & transmission);
};


#endif //IPK24_CHAT_CLIENT_TCP_SESSION_H
