/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 23. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include "../include/Str.h"

std::string str::to_upper(const std::string & input) {
  std::string output = input;
  std::transform(input.begin(), input.end(), output.begin(), ::toupper);
  return output;
}

std::string str::to_lower(const std::string & input) {
  std::string output = input;
  std::transform(input.begin(), input.end(), output.begin(), ::tolower);
  return output;
}