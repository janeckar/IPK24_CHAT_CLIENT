/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 23. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_STR_H
#define IPK24_CHAT_CLIENT_STR_H

#include <string>

namespace str {
    std::string to_upper(const std::string & input);
    std::string to_lower(const std::string & input);
    std::string get_first_word(const std::string & input);
}

#endif //IPK24_CHAT_CLIENT_STR_H
