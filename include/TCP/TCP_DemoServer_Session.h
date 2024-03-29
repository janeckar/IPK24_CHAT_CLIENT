/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 29. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_TCP_DEMOSERVER_SESSION_H
#define IPK24_CHAT_CLIENT_TCP_DEMOSERVER_SESSION_H

#include "TCP_Session.h"

class TCP_DemoServer_Session : public TCP_Session {
  protected:
    void ProcessErr(TCP_Packet & sentPacket, TCP_Transmission & transmission, const string & errMsg) override;
    void ProcessBye(TCP_Packet & sentPacket, TCP_Transmission & transmission) override;
  public:
    void HandleCommand(Command & cmd, TCP_Packet & sentPacket, TCP_Transmission & transmission) override;
    void HandleStartOrAuth(TCP_Packet & sentPacket, TCP_Transmission & transmission) override;
    void HandleAuthorized(TCP_Packet & sentPacket, TCP_Transmission & transmission) override;
    void HandleSigint(TCP_Packet & sentPacket, TCP_Transmission & transmission) override;
};


#endif //IPK24_CHAT_CLIENT_TCP_DEMOSERVER_SESSION_H
