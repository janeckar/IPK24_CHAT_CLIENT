/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 23. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <algorithm>
#include <sstream>
#include "../include/Str.h"

std::string str::to_upper(const std::string & input) {
  std::string output = input;
  std::transform(input.begin(), input.end(), output.begin(), ::toupper);
  return output;
}

std::string str::to_lower(const std::string &input) {
  std::string output = input;
  std::transform(input.begin(), input.end(), output.begin(), ::tolower);
  return output;
}

std::string str::get_first_word(const std::string &input) {
  std::istringstream str_stream(input);
  std::string word;
  str_stream >> word;
  return word;
}

bool str::consistsOf(const std::string &text,const std::function<bool(unsigned char)> &predicate) {
  for(unsigned char c: text){
    if(!predicate(c))
      return false;
  }
  return true;
}

bool str::isAlphaNumHyphen(const char &c) {
  return (('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') || ('0' <= c && c <= '9') || (c == '-'));
}

bool str::isVisibleChar(const char &c) {
  return ('!' <= c && c <= '~');
}

bool str::isVisibleCharSpace(const char &c) {
  return (' ' <= c && c <= '~');
}

bool str::is_username_or_channelId(const std::string &text) {
  return text.size() <= USERNAME_DISPLAYNAME_CHANNELID_MAXLENGTH && consistsOf(text, isAlphaNumHyphen);
}

bool str::is_secret(const std::string &text) {
  return text.size() <= SECRET_MAXLENGTH && consistsOf(text, isAlphaNumHyphen);
}

bool str::is_display_name(const std::string &text) {
  return text.size() <= USERNAME_DISPLAYNAME_CHANNELID_MAXLENGTH && consistsOf(text, isVisibleChar);
}

bool str::is_msg_content(const std::string &text) {
  return text.size() <= MESSAGE_CONTENT_MAXLENGTH && consistsOf(text, isVisibleCharSpace);
}