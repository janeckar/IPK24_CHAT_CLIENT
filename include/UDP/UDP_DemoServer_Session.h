/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 28. 3. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_DEMOSERVER_SESSION_H
#define IPK24_CHAT_CLIENT_UDP_DEMOSERVER_SESSION_H

#include "UDP_Session.h"

class UDP_DemoServer_Session : public UDP_Session {
  protected:
  public:
    /**
     * If the command which enters user is about sending packet
     * it will sent this packet once and sets this packet to transmission class,
     * so it is possible to retransmit this packet if no packet is received
     * @param transmission reference to a transmission class
     */
    void HandleCommand(Command & strCmd, UDP_Transmission & transmission) override;
    void HandleSessionStart(UDP_Transmission & transmission) override;
    void HandleSessionAuth(UDP_Transmission & transmission) override;
    void HandleSessionAuthorized(UDP_Transmission & transmission) override;
    void HandleSessionError(UDP_Transmission & transmission) override;
    void HandleSessionBye(UDP_Transmission & transmission) override;
    void HandleSessionEnd(UDP_Transmission & transmission) override;
    void HandleSessionTimeout(Command & commands, UDP_Transmission & transmission) override;
    void HandleSigint(UDP_Transmission & transmission) override;
};


#endif //IPK24_CHAT_CLIENT_UDP_DEMOSERVER_SESSION_H
