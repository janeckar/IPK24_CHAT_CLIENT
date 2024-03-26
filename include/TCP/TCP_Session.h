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
  private:
    void HandleCommand(Command & cmd, TCP_Transmission & transmission, TCP_Packet & sentPacket);
    void HandleStart(TCP_Transmission & transmission, TCP_Packet & sentPacket);
    void HandleAuthorized(TCP_Transmission & transmission, TCP_Packet & sentPacket);
    void HandleError(TCP_Transmission & transmission, TCP_Packet & sentPacket);
    void HandleBye(TCP_Transmission & transmission, TCP_Packet & sentPacket);
    void ProcessErr(TCP_Transmission & transmission, TCP_Packet & sentPacket, const string & errMsg);
    void ProcessBye(TCP_Transmission & transmission, TCP_Packet & sentPacket);
    void SendByePacket(TCP_Packet & sentPacket, TCP_Transmission & transmission);
    void SendErrPacket(TCP_Packet &sentPacket, TCP_Transmission &transmission, const string & errMsg);
  public:
    TCP_Session() = default;
    static void Start(int sockfd);
};


#endif //IPK24_CHAT_CLIENT_TCP_SESSION_H
