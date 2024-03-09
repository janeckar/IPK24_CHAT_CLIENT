/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 9. 3. 2024                 *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include <sstream>
#include "../include/Command.h"
#include "../include/Str.h"

using namespace std;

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
      arguments = cmd_stream.str();
      if(cmd_word == "auth"){
        ParseAuthArguments(arguments);
      } else if (cmd_word == "join"){
        //TODO
      } else if (cmd_word == "rename"){
        //TODO
      } else {
        // TODO print help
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
    || !str::isDisplayName(auth.displayName)
    || arg_stream.good()){
    type = C_UNKNOWN;
  }
}

Command WaitForCommand(){
  string str_command;
  Command cmd;
  getline(cin, str_command, '\n');
  cmd.ReadCommand(str_command);
  cmd.GetCommandType()
}