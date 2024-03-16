/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 27. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <iostream>
#include "../include/Output.h"

using namespace std;

const bool debug = true; // TODO before release set to false

void output::printInternalError(const std::string &errorMsg) {
  cerr << "ERROR: " << errorMsg << endl;
}

void output::printIncomingError(const std::string &displayName, const std::string &messageContent) {
  cerr << "ERROR FROM " << displayName << ": " << messageContent << endl;
}

void output::printMessage(const std::string &displayName, const std::string &messageContent) {
  cout << displayName << ": " << messageContent << endl;
}

void output::printReply(bool result, const std::string &reason) {
  if(result){
    cerr << "Success: " << reason << endl;
  } else {
    cerr << "Failure: " << reason << endl;
  }
}

void output::printCommandHelp(){
  cout << "========================================================================================" << endl
       << "Commands are prefixed with '/' and all fields in {} cannot contain spaces." << endl
       << "/auth {Username} {Secret} {DisplayName} ... authorize user, sets displayName " << endl
       << "   and joins user to default channel" << endl
       << "/join  {ChannelID} ........................ connects to specific channel" << endl
       << "/rename {DisplayName} ..................... locally changes user name which is displayed" << endl
       << "/help ..................................... prints this help" << endl
       << "========================================================================================" << endl;
}

void output::exitInternalError(const std::string & error){
  printInternalError(error);
  exit(EXIT_FAILURE);
}

void output::dbgError(const std::string &error) {
  if(debug) {
    cerr << "Debug: " << error << endl;
  }
}