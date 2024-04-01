/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 9. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_COMMAND_H
#define IPK24_CHAT_CLIENT_COMMAND_H

#include <string>
#include <variant>
#include <queue>
#include "UDP/UDP_Session.h"

class Command {
  public:
    enum Type {
        C_UNKNOWN = 0,
        C_AUTH = 1,
        C_JOIN = 2,
        C_RENAME = 3,
        C_HELP = 4,
        C_MSG = 5,
        C_BYE = 6,
        C_REPLY = 7,
        C_EXPECT = 8,
        C_LOOSE = 9,
        C_ERROR = 10
    };

    struct AUTH {
        std::string username;
        std::string secret;
        std::string displayName;
    };

    struct JOIN {
        std::string channelId;
    };

    struct RENAME {
        std::string displayName;
    };

    struct MSG {
        std::string msg;
    };

  protected:
    Type type;
    std::variant<AUTH, JOIN, RENAME, MSG> cmdArgs;
    std::queue<string> strCommands;
    bool endOfLineFeed = false;

    void ParseAuthArguments(const std::string & arguments);
    void ParseJoinArguments(const std::string & arguments);
    void ParseRenameArguments(const std::string & arguments);
  public:

    Command();
    Type GetType() { return type; };
    AUTH GetAuthArgs();
    JOIN GetJoinArgs();
    RENAME GetRenameArgs();
    MSG GetMsgArgs();

    virtual void ReadCommand(const std::string & command);
    void Push(const std::string & command);
    void SetEndOfFile() { endOfLineFeed = true; };
    /**
     * Replaces internal command with next from queue
     * and if the queue is empty nothing happens
     * @return true whether there were available command
     */
    virtual bool NextCommand();
    [[nodiscard]] bool Available() const;
    virtual void PrintCommandHelp();
};

#endif //IPK24_CHAT_CLIENT_COMMAND_H
