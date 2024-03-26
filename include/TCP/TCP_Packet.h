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
  public:
    enum ERROR : uint8_t {
        E_TYPE    = 0b0000'0001,
        E_ID      = 0b0000'0010,
        E_DNAME   = 0b0000'0100,
        E_SECRET  = 0b0000'1000,
        E_RESULT  = 0b0001'0000,
        E_CONTENT = 0b0010'0000,
        E_FORMAT  = 0b0100'0000,
        E_CRLF    = 0b1000'0000,
        E_NONE    = 0
    };
  private:
    string msg;
    uint8_t errors = E_NONE; // todo maybe not needed and i could use exceptions
    Packet::Type type = UNKNOWN;
    vector<string> contents;
    bool result = false;

    void ReadType(int & index);
    void ReadID(int & index);
    void ReadDName(int & index);
    void ReadSecret(int & index);
    void ReadContent(int & index);
    void ReadResult(int & index);
    void MatchFormat(int & index, const string & match);
    void MatchAS(int & index);
    void MatchIs(int & index);
    void MatchFrom(int & index);
    void MatchUsing(int & index);
    void MatchCRLF(int & index);

    void ReadAuth(int & index);
    void ReadJoin(int & index);
    void ReadMsgOrErr(int & index);
    void ReadReply(int & index);

    void AppendAuth();
    void AppendJoin();
    void AppendMgsOrErr();
    void AppendReply();

  public:
    const string & GetMsg() { return msg; };

    TCP_Packet()=default;
    explicit TCP_Packet(const string &msg);
    void SetResult(bool Result);
    void SetMsg(const string & message) { msg = message; };
    void SetAuthPacket(const string & ID, const string & DName, const string & Secret);
    void SetJoinPacket(const string & ID, const string & DName);
    void SetMsgPacket(const std::string &DName, const std::string &Msg);
    void SetErrPacket(const std::string &DName, const std::string &ErrMsg);
    void SetReplyPacket(bool Result, const string & Content);
    void SetByePacket();

    [[nodiscard]] bool GetResult() const { return result; };
    [[nodiscard]] string StrError() const;
    [[nodiscard]] bool AnyError() const { return errors != E_NONE; };

    /**
     * When the packet has not right contents it can throw std::length_error
     */
    void WritePacketContent() override;
    void ReadPacketContent() override;
    [[nodiscard]] Type GetPacketType() const override { return type; };
    void PrintPacket() const override;
};

#endif //IPK24_CHAT_CLIENT_TCP_PACKET_H
