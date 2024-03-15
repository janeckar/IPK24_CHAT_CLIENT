/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 9. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include <sstream>
#include "../include/Command.h"
#include "../include/Str.h"
#include "../include/Output.h"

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

Command::Command() : type(C_UNKNOWN) {};

void Command::ReadCommand(const std::string & command) {
  stringstream cmd_stream(command);
  string cmd_word;
  string arguments;
  if(cmd_stream.good()){
    int c = cmd_stream.get();
    // command section
    if(c == '/'){
      cmd_stream >> cmd_word;
      cmd_word = str::toLower(cmd_word);
      getline(cmd_stream, arguments);
      if(cmd_word == "auth"){
        ParseAuthArguments(arguments);
      } else if (cmd_word == "join"){
        ParseJoinArguments(arguments);
      } else if (cmd_word == "rename"){
        ParseRenameArguments(arguments);
      } else {
        type = C_HELP;
      }
    } else{ // message to be sent
      type = C_MSG;
      MSG msg{command};
      cmdArgs = msg;
    }
  } else{
    type = C_UNKNOWN;
  }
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
  output::printCommandHelp();
}

Command WaitForCommand(UDP_Session::State cur_state){
  string str_command;
  Command cmd;
  do {
    getline(cin, str_command, '\n');
    cmd.ReadCommand(str_command);
    auto cmdtype = cmd.GetType();
    if (cmdtype == Command::C_HELP) {
      Command::PrintCommandHelp();
      continue;
    } else if (cmdtype == Command::C_UNKNOWN){
      output::printInternalError("Try to type '/help' for supported Commands.");
      continue;
    } else if ((cmdtype != Command::C_RENAME && cmdtype != Command::C_AUTH) && cur_state == UDP_Session::start){
      output::printInternalError("First authorize with use of '/auth' command. For additional help '/help'.");
      continue;
    } else if (cmdtype == Command::C_AUTH && cur_state == UDP_Session::authorized){
      output::printInternalError("Already authorized try to write message without the command prefix '/' to default channel.");
      continue;
    }
    return cmd;
  } while (true);
}