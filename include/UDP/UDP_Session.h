/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 8. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_UDP_SESSION_H
#define IPK24_CHAT_CLIENT_UDP_SESSION_H

#include <memory>
#include <queue>
#include "../arg_parse.h"
#include "../UDP/UDP_AUTH_Packet.h"
#include "../UDP/UDP_JOIN_Packet.h"
#include "../UDP/UDP_CONFIRM_Packet.h"
#include "../UDP/UDP_BYE_Packet.h"
#include "../UDP/UDP_ERR_Packet.h"
#include "../UDP/UDP_MSG_Packet.h"
#include "../UDP/UDP_REPLY_Packet.h"
#include "../UDP/UDP_Transmission.h"

class Command;

class UDP_Session {
  public:
    enum State{
        start      = 0,
        authorized = 1,
        error      = 2,
        bye        = 3,
        end        = 4
    };
  private:
    uint16_t msgId = -1;
    uint16_t lastReceivedMsgID = 0;
    string displayName;
    string errorMsg;
    State state = start;

    /**
     * If the command which enters user is about sending packet
     * it will sent this packet once and sets this packet to transmission class,
     * so it is possible to retransmit this packet if no packet is received
     * @param transmission reference to a transmission class
     */
    void HandleCommand(Command & strCmd, UDP_Transmission & transmission);
    void HandleSessionStart(Command & commands, UDP_Transmission & transmission);
    void HandleSessionAuthorized(Command & commands, UDP_Transmission & transmission);
    void HandleSessionError(UDP_Transmission & transmission);
    void HandleSessionBye(UDP_Transmission & transmission);
    void HandleSessionTimeout(Command & commands, UDP_Transmission & transmission);
    void SendByePacket(UDP_Transmission & transmission);
    void SendErrorPacket(const string & errMsg, UDP_Transmission & transmission);
    unique_ptr<UDP_ERR_Packet> CreateErrPacket();
  public:
    UDP_Session();
    State GetState() { return state; };
    uint16_t GetLastReceivedMsgID() { return lastReceivedMsgID; };
    void SetLastReceivedMsgID(uint16_t receivedMsgID) { lastReceivedMsgID = receivedMsgID; };
    unique_ptr<UDP_AUTH_Packet> CreateAuthPacket(const string & username, const string & display_name, const string & secret);
    unique_ptr<UDP_JOIN_Packet> CreateJoinPacket(const string & channelID);
    unique_ptr<UDP_MSG_Packet> CreateMsgPacket(const string & msg);
    unique_ptr<UDP_ERR_Packet> CreateErrPacket(const string & errmsg);
    unique_ptr<UDP_BYE_Packet> CreateByePacket();
    unique_ptr<UDP_CONFIRM_Packet> CreateConfirmPacket(uint16_t refMsgId);
    void ChangeDisplayName(const string & display_name);
    void ChangeState(State next_state);

    /**
     * @brief Reads from recvBuffer and returns packet class.
     * @param buffer with written packet content
     * @return unique ptr to UDP_Packet which is some of the derived classes
     * @throws std::logic_error exception when
     * it is in not a good format
     */
    static std::unique_ptr<UDP_Packet> ReadIncomingPacket(const vector<unsigned char> & buffer);
    static void Start(ArgsClient args, int sockfd);
    static void PrintReceivedPacket(UDP_Packet* receivedPacket);
};


#endif //IPK24_CHAT_CLIENT_UDP_SESSION_H
