/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 9. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include <sstream>
#include "../include/Command.h"
#include "../include/Str.h"
#include "../include/IO.h"

using namespace std;

Command::AUTH Command::GetAuthArgs() {
   auto ptr = std::get_if<AUTH>(&cmdArgs);
   if(ptr != nullptr){
     return *ptr;
   } else {
     throw std::logic_error("Command has not the AUTH Command arguments.");
   }
}

Command::JOIN Command::GetJoinArgs() {
  auto ptr = std::get_if<JOIN>(&cmdArgs);
  if(ptr != nullptr){
    return *ptr;
  } else {
    throw std::logic_error("Command has not the JOIN Command arguments.");
  }
}

Command::RENAME Command::GetRenameArgs() {
  auto ptr = std::get_if<RENAME>(&cmdArgs);
  if(ptr != nullptr){
    return *ptr;
  } else {
    throw std::logic_error("Command has not the RENAME Command arguments.");
  }
}

Command::MSG Command::GetMsgArgs() {
  auto ptr = std::get_if<MSG>(&cmdArgs);
  if(ptr != nullptr){
    return *ptr;
  } else {
    throw std::logic_error("Command has not the MSG Command arguments.");
  }
}

Command::Command() : type(C_UNKNOWN) {}

void Command::ReadCommand(const std::string & command) {
  stringstream cmd_stream(command);
  string cmd_word;
  string arguments;
  if(cmd_stream.good()) {
    int c = cmd_stream.get();
    // command section
    if (c == '/') {
      cmd_stream >> cmd_word;
      cmd_word = str::toLower(cmd_word);
      getline(cmd_stream, arguments);
      if (cmd_word == "auth") {
        ParseAuthArguments(arguments);
      } else if (cmd_word == "join") {
        ParseJoinArguments(arguments);
      } else if (cmd_word == "rename") {
        ParseRenameArguments(arguments);
      } else if (cmd_word == "help") {
        type = C_HELP;
      } else {
        type = C_UNKNOWN;
      }
    } else if(!command.empty()){ // message to be sent
      io::printDbg("got here");
      type = C_MSG;
      MSG msg{command};
      if(!str::isMsgContent(command)){
        type = C_UNKNOWN;
      }
      cmdArgs = msg;
    } else{
      type = C_UNKNOWN;
    }
  }
}

void Command::Push(const std::string &command) {
  if(endOfLineFeed){
    throw std::logic_error("No command should be pushed, EOF reached.");
  }
  strCommands.push(command);
}

bool Command::NextCommand() {
  bool result = !strCommands.empty();
  if(result) {
    ReadCommand(strCommands.front());
    strCommands.pop();
  } else if(endOfLineFeed){ // end of line feed reached
    type = C_BYE;
    endOfLineFeed = false;
    result = true;
  }
  return result;
}

bool Command::Available() const {
  bool result = !strCommands.empty();
  if(!result && endOfLineFeed){
    result = true;
  }
  return result;
}

void Command::ParseAuthArguments(const string & arguments){
  type = C_AUTH;
  stringstream arg_stream{arguments};
  AUTH auth;
  arg_stream >> auth.username;
  arg_stream >> auth.secret;
  arg_stream >> auth.displayName;
  cmdArgs = auth;

  if(!str::isUsernameOrChannelId(auth.username)
    || !str::isSecret(auth.secret)
    || !str::isDisplayName(auth.displayName)){
    type = C_UNKNOWN;
  }
}

void Command::ParseJoinArguments(const std::string &arguments) {
  type = C_JOIN;
  stringstream arg_stream{arguments};
  JOIN join;
  arg_stream >> join.channelId;
  cmdArgs = join;

  if(!str::isUsernameOrChannelId(join.channelId)){
    type = C_UNKNOWN;
  }
}

void Command::ParseRenameArguments(const std::string &arguments) {
  type = C_RENAME;
  stringstream arg_stream{arguments};
  RENAME rename;
  arg_stream >> rename.displayName;
  cmdArgs = rename;

  if(!str::isDisplayName(rename.displayName)){
    type = C_UNKNOWN;
  }
}

void Command::PrintCommandHelp() {
  io::printCommandHelp();
}