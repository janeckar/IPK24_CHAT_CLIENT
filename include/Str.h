/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 23. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#ifndef IPK24_CHAT_CLIENT_STR_H
#define IPK24_CHAT_CLIENT_STR_H

#include <string>

namespace str {
    const int SECRET_MAXLENGTH = 128;
    const int USERNAME_DISPLAYNAME_CHANNELID_MAXLENGTH = 20;
    const int MESSAGE_CONTENT_MAXLENGTH = 1400;
    std::string to_upper(const std::string &input);
    std::string to_lower(const std::string &input);
    std::string get_first_word(const std::string &input);
    bool consistsOf_alpha_num_hyphen(const std::string &text);
    bool consistsOf_visible_char(const std::string &text);
    bool consistsOf_visible_char_space(const std::string &text);
    bool is_username_or_channelId(const std::string &text);
    bool is_secret(const std::string &text);
    bool is_display_name(const std::string &text);
    bool is_msg_content(const std::string &text);
}

#endif //IPK24_CHAT_CLIENT_STR_H
