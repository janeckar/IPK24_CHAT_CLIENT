/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 9. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_COMMAND_H
#define IPK24_CHAT_CLIENT_COMMAND_H

#include <string>
#include <variant>
#include "UDP/UDP_Session.h"

class Command {
  public:
    enum Type {
        C_UNKNOWN = 0,
        C_AUTH = 1,
        C_JOIN = 2,
        C_RENAME = 3,
        C_HELP = 4,
        C_MSG = 5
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

    AUTH GetAuthArgs();
    JOIN GetJoinArgs();
    RENAME GetRenameArgs();
    MSG GetMsgArgs();

    Type GetType() { return type; };

    Command();
    void ReadCommand(const std::string & command);
    static void PrintCommandHelp();

  private:
    Type type;

    std::variant<AUTH, JOIN, RENAME, MSG> cmdArgs;

    void ParseAuthArguments(const std::string & arguments);
    void ParseJoinArguments(const std::string & arguments);
    void ParseRenameArguments(const std::string & arguments);
};

/**
 * Waits for commands from stdin from user if the command is help or unknown
 * it prints help.
 * @return 4 possible types of commands (C_AUTH, C_JOIN, C_RENAME, C_MSG)
 */
Command ParseCommand(UDP_Session::State cur_state, string strCommand);

#endif //IPK24_CHAT_CLIENT_COMMAND_H
