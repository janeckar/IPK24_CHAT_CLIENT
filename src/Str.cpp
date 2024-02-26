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

bool str::consistsOf_alpha_num_hyphen(const std::string &text) {
  for(unsigned char c: text){
    if(('A' >= c || c >= 'Z') && ('a' >= c || c >= 'z') && ('0' >= c || c >= '9') && (c != '-'))
      return false;
  }
  return true;
}

bool str::consistsOf_visible_char(const std::string &text) {
  for(unsigned char c: text){
    if('!' >= c || c >= '~')
      return false;
  }
  return true;
}

bool str::consistsOf_visible_char_space(const std::string &text) {
  for(unsigned char c: text){
    if(' ' >= c || c >= '~')
      return false;
  }
  return true;
}

bool str::is_username_or_channelId(const std::string &text) {
  return text.size() <= USERNAME_DISPLAYNAME_CHANNELID_MAXLENGTH && consistsOf_alpha_num_hyphen(text);
}

bool str::is_secret(const std::string &text) {
  return text.size() <= SECRET_MAXLENGTH && consistsOf_alpha_num_hyphen(text);
}

bool str::is_display_name(const std::string &text) {

}

bool str::is_msg_content(const std::string &text) {

}